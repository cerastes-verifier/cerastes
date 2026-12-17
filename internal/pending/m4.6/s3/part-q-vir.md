# Part Q (question 597's lift), the VIR half: design (il-analyst-q, 2026-12-16)

Status: design only; no `src/` edit before `build/m4.6/s3/GO-Q`. Every claim is marked [R] (read in code or measured this session, with
the file and line or the file under `build/m4.6/s3/il-analyst-q/`) or [I] (inferred). Probe directory: `build/m4.6/s3/il-analyst-q/` (call it `Q/`).

## 0. Outcome and the decisions I need

**The lift needs no new VIR node and, for C++ programs, almost no new lowering**: `r || !forall(...)` is `Binary(LOr, L, Unary(Not, Forall))` (C23:
the right operand under the `ToBool(BoolToInt(.))` round trip), `lower.cpp` already writes `a || F` as `!a ==> F` for any `F` that holds a quantifier
(`lower.cpp:17026-17030`) [R], `Unary Not` lowers as `low::not_(operand)` with the guard passed through unchanged (`lower.cpp:16851-16856`) [R]. What
the lift needs is (a) a positively identified acceptance in `check.cpp`, (b) a lowering rule for the C23 round trip and a loud backstop for every
other `!forall`, (c) one change to `__wf`'s `prior` (a negated clause assumes nothing), (d) cases. The hand-made Viper of the form I recommend verifies
the helper (5.7 s), S61 (c)'s `memcmp` and `strcmp` over the real emitted Viper (about 37 s each) and an `all_same` loop caller (13.9 s); every twin fails
at its row (section 4).

Decisions for the orchestrator (my recommendation first):
1. **Accepted position: the whole `ensures` clause is `L || !forall(...)`** (after the `ToBool(BoolToInt(.))` round trip), `L` holding no quantifier,
   in the `ensures` of a `pure` function that is no predicate and no getter. Not under `&&`, not nested right (`x || (r || !F)`), not an arm of `?:`.
   `r || c || !F` is accepted (it parses `(r || c) || !F`: `L = r || c`). Option W (cost: a few lines, one filter in `__wf`'s prior, tests): also a top-level
   `&&` conjunct, so that `(!r || F) && (r || !F)` is one clause (test-mutator's P11/N18). I recommend no W: the consumer writes two `CERASTES_ENSURES`
   (record 0075 item 14), the owner's answer says "as the right operand of `||`", and every extra shape is an extra row for the audit.
2. **Viper form A**: `(!L) ==> (!(forall ... ))` (the lowering's own `||` rule), not the S61 contrapositive `forall ==> r` (form B). Measured equal
   (section 4); A needs no rewriting and keeps every guard, obligation and `__wf` row exactly where the positive form has it.
3. **A negated clause adds nothing to `__wf`'s `prior`** (section 2.4), so the only line in any emitted program that holds `!(forall` is the Viper
   function's own `ensures` line. This is the whole job of the lint's new rule (section 6): admit `ensures GUARD ==> (!(forall ...))` on a `pf_` function.
4. The getter exclusion has no must-fail test (a getter cannot frame a quantified read: its `requires` admits instances only, `check.cpp`
   `pure_contract_rules`); it is a one-condition backstop, argued in 1.3. Tell me if you want it dropped.

## 1. VIR and `check.cpp`

### 1.1 Representation
No new `Expr::Kind`. The negated quantifier is `Expr::Kind::Unary` (`uop == UnaryOp::Not`) whose operand is a `Forall` (`vir.h:612` [R]); the clause is
`Binary(LOr, a = L, b = N)`. What the encoder builds (`encode.cpp:27312-27323` for `eok_not`, `:18182-18210` for `logical`) [R]:
C++20: `N = Not(Forall)`; C23: `N = ToBool(BoolToInt(Not(Forall)))` (`logical_result` wraps in `BoolToInt` when the node's type is `int`;
`clause_bool` wraps in `ToBool`), and the whole clause may itself be `ToBool(BoolToInt(LOr))`. I have not seen the C23 shape in an `--il_display`/VIR
dump (the encoder refuses the shape today, and there is no VIR dump); it is read from the encoder's code and from today's output for the positive
twin: `qa.vpr:47` prints `(!(((!result) ? 1 : 0) != 0)) ==> (forall ...)` for `!r || F` in C23 [R, `Q/qa/qa.vpr`], i.e. the left operand is `ToBool(BoolToInt(Not(Result)))`
and the right operand is the `Forall` bare. [I] for `Not(ToBool(BoolToInt(F)))` inside the `!`: the rule below peels it too (costless, meaning-preserving).

One shared helper in `vir.h`/`vir.cpp` (used by `check.cpp` and `lower.cpp`, so the two cannot drift):

    // The quantifier of `!forall(...)`: `e` after the `ToBool(BoolToInt(x))` round trips is `Unary(Not, y)` and `y` after the round trips is a `Forall`; else null.
    const Expr* negated_forall(const Expr* e);

(`lower.cpp:13452` already has the private `bool_core` for the round trip; it moves to `vir.cpp` as the shared peel.)

### 1.2 The rule in `check.cpp`
`mark_forall_positions` (`check.cpp:4352` [R]) gains a parameter `neg_ok` that is true only on the first call of `clause()` (`check.cpp:4242-4264`) for
`Ctx::Ensures` of a function with `fn_->pure && !fn_->predicate && !is_getter(*fn_)`, and false on every recursive call (so the position is "the clause
itself", never a conjunct, an arm or a nested operand). In it:

* `ToBool(BoolToInt(x))` (the existing case at `:4392`): recurse with the same `neg_ok` (a round trip is no position).
* `Binary(LOr)` (the existing case at `:4369`): the existing refusal stays first (`mentions_forall(e->a)`: a quantifier anywhere in the left operand). Then
  `if (neg_ok && (nf = negated_forall(e->b)) != nullptr)`: record the `Not` node `neg_ok_nodes_.insert(<the Unary node>)`; do not insert `nf` into `forall_ok_`.
  Otherwise the existing `mark_forall_positions(e->b, loop_site)` with `neg_ok = false`.
* every other case: `neg_ok` is dropped.

`expr()`'s `Unary` case (`check.cpp:6279`) sets `accepted_neg_forall_ = negated_forall(&e)` just before `sub(e.a)` when `e` is in `neg_ok_nodes_`;
`forall_node` (`:4765`) accepts a quantifier when `forall_ok_.count(&e) != 0` **or** `&e == accepted_neg_forall_` (and resets it); every other shape reaches the existing
refusal, unchanged text ("a quantifier in a position that is not positive ... under `!` ... M4.8"). The set is keyed by the `Not` **node**, not by the `Forall`: a `Forall`
node reached any other way (shared pointer, another parent) is refused as before. All other `forall_node` rules (function, arguments, shape, classes) apply to the accepted
quantifier unchanged. A loop invariant, a `check` (`loop_site`), a `requires`, an `ensures` of any other function: `neg_ok` is false there, so every such `!forall` keeps its refusal.

The encoder's twin is `mark_forall_positions` at `encode.cpp:21314` [R]: it must accept exactly this and nothing else at depth 0 (the clause itself, `eok_lor` whose right operand,
after generated conversions, is `eok_not` of a `cerastes_forall` call, in the `ensures` of a `pure` function). If the encoder accepts more, `check_program` refuses it with the existing text.

### 1.3 Why exactly this position is sound to accept (the argument the record needs)
The shape `L || !F` claims: if `L` is false then there is an index `i` of the bound type for which `E(i)` is false. The lowering writes it as `!L ==> !forall q.. :: A(q) ==> E(q)`. It is sound
when (i) `forall(...)` with the same arguments and body, in a **positive** position, is sound (record 0061, audited), and (ii) the negation does not change which obligations are asked, on which path, or which
facts the quantified value is read against. (i) is the record; (ii) is section 2 and 3. The value `E(q)` of a read the heap does not frame is a default (`0` in the `ite` chain, `lower.cpp` reads, `Q/qa/qa.vpr:48`);
a positive `forall` over such a default can prove too little only if the framing row is not asked, and a negated one can prove too much (a spurious witness) only if the same row is not asked: in both polarities the row is
`prior && guard ==> forall q :: range(i) && path(q) ==> framed(q)` and it is asked for **every** `q` in range whatever the value of `E` (section 2.2). The restriction to a read `pure` function's `ensures` is the owner's
(answer 597): the lowering of a `pure` function's `ensures` has one state and the chains over its own `requires` sites (`lower.cpp:34749`), and the Viper function's postcondition is the form the helper needs; I do not widen it.
The getter exclusion: a getter's `requires` holds instances only (`pure_contract_rules`, `check.cpp:9749-9830`), so a quantified read through a pointer argument is never framed there; the shape cannot be written, and the
condition `!is_getter` keeps the position identified by what it is, not by what happens to be refused elsewhere.

## 2. Lowering

### 2.1 The text
`lower.cpp`, `binary()`, the `LOr` case (`:17012-17035` [R]). Today, for `cmode_ != None && has_forall(e.b)` it returns `Implies(not_(a.e), b.e)` with `b` lowered from `*e.b` at `:16983`. Change (all in `Method`/`Wf`
mode of a `pure` function's `ensures`, i.e. the only place `check.cpp` lets the shape in):

1. before `LV b {lower(*e.b, ...)}`: `const Expr* nf {lazy_or && cmode_ != CMode::None ? negated_forall(e.b) : nullptr}`; if non-null, set the member `neg_site_ = nf` and lower the **peeled** core
   `Unary(Not, Forall)` (so C23 prints the same text as C++20: no `((x) ? 1 : 0) != 0` wrapper around a quantifier); clear `neg_site_` after. For every other `e.b` the call is `lower(*e.b, ...)` as today.
2. `unary()` (`:16851`), `UnaryOp::Not`: `if (const Expr* f = negated_forall(&e); f != nullptr && f != neg_site_) internal_error(e.loc, "a quantifier under `!` reached lowering outside the position record 0061 item 3 (as amended by 0075 item 14) accepts")`. A path that lowers a `!forall` any other way is an internal error, never silent text.

The line printed (`pf_` function, `Q/h_a.vpr:48`, measured [R]):

    ensures (!result) ==> (!(forall q0: Int, q1: Int :: { loc(block_of(p_a__0), q0), loc(block_of(p_b__1), q1) } (RANGE && q1 == offset_of(p_b__1) + (q0 - offset_of(p_a__0))) ==> BODY))

`RANGE`, `BODY`, the binders and the trigger set are exactly those of the positive clause (the same `forall_expr` call, `lower.cpp:13769`); only the guard `(!result)` (`low::not_(a.e)`) and the `!( )` are new. `emit.cpp`
needs no change: `Un` prints `(!` + operand + `)` and a non-top `Forall` is parenthesized (`emit.cpp:71-74, 117-141` [R]). `split_conjuncts` (`lower.cpp:32138`) passes `Implies(g, Un(Not, Forall))` through as one line (its default
branch), so `pure_function` (`:34239`) emits exactly one `ensures` per clause; the error map entry of the line is the existing `postcondition.violated` (the position map is keyed by the line: a false converse reports
"`bytes_equal` may return a value that its postcondition does not allow" at the return with the note at the clause, `Q/h_a_fc.out`).

The two lines of the helper, side by side (C23 and C++20 print the same converse; the first line differs only in its guard's C-spelling, as today):

    ensures (!(((!result) ? 1 : 0) != 0)) ==> (forall q0: Int, q1: Int :: { ... } (RANGE && q1 == ...) ==> BODY)      -- C23 `!r || F`; C++20 `result ==> (forall ...)`   (today, `Q/qa/qa.vpr:47`)
    ensures (!result) ==> (!(forall q0: Int, q1: Int :: { ... } (RANGE && q1 == ...) ==> BODY))                       -- `r || !F`, both modes   (new, `Q/h_a.vpr:48`)

and the converse's two `__wf` rows (one per read class's binder; `Q/h_a_wf.vpr:97-98`, copies of the first clause's `:95-96` with the guard replaced; the real ones come from the build):

    assert (PRIOR && (!res)) ==> (forall q0: Int :: { hvq_pf_bytes_equal__0__p_a__0_pre(q0) } (RANGE(q0) && PATH(q0)) ==> FRAMED_a(q0))
    assert (PRIOR && (!res)) ==> (forall q1: Int :: { hvq_pf_bytes_equal__0__p_b__1_pre(q1) } (RANGE(q1) && PATH(q1)) ==> FRAMED_b(q1))

(`PRIOR` the `requires` (and the first clause is not in it here; in the real lowering it is: positive clauses are added, the negated one never).)

Against S61's fixture: S61 wrote the converse as `ensures forall... ==> result` (form B). The two are one Z3 formula after the post-axiom is built (`SMT`: `(=> (not result) (not (forall ...)))` sits under the axiom's own
`forall s args`, `Q/smt/logfile-00.smt2:10958-10962` [R]; `result ==> ...` vs `forall ==> result` differ only in the order of the disjuncts). Measured both (section 4).

### 2.2 Well-formedness (`f__wf`): every read is checked for every `k`, and nothing only where it holds trivially
`wf_method` (`lower.cpp:34724`) lowers each `ensures` with `CMode::Wf` through the same `lower()` (`go`, `:34740`), and emits `assert (prior && o.guard) ==> o.cond` for every obligation `o`
(`:34756`). For the quantifier, `forall_expr` (`:13769`) returns the value `forall binders :: {sets} antecedent ==> v.e` and, in `Wf` mode, one **row per obligation of the body**, per read class:
`forall q_view :: { hvq_<m>__<p>_pre(q) } range(i) && o.guard ==> o.cond`, passed to `obl(full, guard, ...)` with `guard` = the guard of the site (`:13915-13975` [R]). Three facts make the negation harmless:

* The rows are **separate asserts that never mention the value** of `E` or of the quantifier. They are asserted for every `q` with `range(i) && o.guard(q)` where `o.guard` is the path **inside** `E` (for `byte_same`: `i <= k && k < n`, so the read `a[k]` is
  asked for every `k` in `[i, n)`; for `k` outside, `E` is true by its first disjunct and nothing is read, so no obligation is owed). Whether `E(k)` is true or false for that `k` plays no part: the row is not "if `E(k)` fails then ...".
  So the negated clause owes the framing of `a[k]` for every `k` in `[i, n)` (not only for a witness, not only where `E` is true), exactly as the positive clause does (copied from the positive clause's rows,
  `Q/h_a_wf.vpr`, 5.2 s).
* The site guard of a `||` is `guard && !L` (`binary()`, `:16973`: `gb = low::and_(guard, low::not_(a.e))`, passed to the right operand): the quantifier is evaluated, and its rows asked, only where `L` is false, which is exactly where the
  clause claims anything (C's `||` evaluates `!F` only then). `Unary Not` passes the same `guard` to its operand (`unary()`: `lower(*e.a, env, guard, ...)`), so rows under `!F` carry `!L`, the guard of `||`'s short circuit, and nothing else.
  A `k` on the branch where `L` is true is never asked and never claimed. The clause says nothing there.
* **No row sits only on the branch where the negated claim holds trivially.** The only branches are `L` true (clause true, no row, correct: not evaluated in C) and `L` false (rows asked for all `k`). Inside `E` the same holds as for the
  positive clause: a row per path of `E`. A twin proves it: the `permission` row at the clause's quantifier must fire for a read one past the held range **in the negated clause alone** (case `negq_unframed_read`, section 5), and
  cases with `L` a formal condition (`negq_guard_*`) show the guard sits on the rows.
Trailing arguments (`forall_expr`, `:13780-13805`): each is lowered with `lower(*a, env, guard, ...)`, so its own obligations are rows at the site under `!L`, outside the binder, in evaluation order, whatever the polarity (record 0061 item 3, B1).

### 2.3 The method's other uses of a pure function's `ensures`
`wf_method` for a **caller** (a function whose contract holds an application of the helper): fact (ii) assumes only callee `ensures` clauses that read no memory and hold no quantifier or application
(`lower.cpp:34576`: `reads_heap(*c.expr) || has_forall(c.expr)` skips it) [R]; the quantifier clauses of a callee are the `requires` ones (`pf_lines`, `PfLine::Kind::Quant`, `apply_node` `:33646-33650`). So no use of the helper's
negated clause is lowered at an application; callers learn it from the Viper function's post-axiom (section 4). [R]

### 2.4 `__wf`'s `prior`
`wf_method` adds each earlier clause to `prior` (`:34952-34958`), a quantified clause by its `split_conjuncts` parts. Change: **a clause whose lowered parts contain a negated quantifier adds nothing** (the check is on the `LExpr`:
a `Un(Not, e)` with `lexpr_has_forall(e)`). Dropping an assumed hypothesis can only make later rows harder to prove (fail closed), so it is sound; the point is that no `assert` antecedent in any emitted program holds `!(forall`
(and the lint's `assert`/prior rules stay as they are). Without the change, a later `ensures` of the same function would carry `(!res) ==> (!(forall ... hvq ...))` in the antecedent of its rows: sound, but a second shape for the lint and
the audit. (The hand-made `__wf` with both clauses verifies without the prior: `Q/h_a_wf.vpr` 5.2 s, `Q/as_a_wf.vpr` 14.1 s [R].)

## 3. 0061 item 6's class rows, and every other row the lowering puts beside a quantifier, under `!`

The rule I applied: a piece that **defines which values the quantifier ranges over** stays inside the negation (negation of `forall x :: D(x) ==> E(x)` is `exists x :: D(x) && !E(x)`: moving `D` out would change the claim);
a piece that is a **separate fact or obligation** stays outside it (a row, an assumed fact). The negated line prints `!( forall ... :: D ==> E )`, so `D` is inside by construction.

| Row (record, where) | What it is | Under `!` | Reason |
|---|---|---|---|
| the bound variable's type range, `range_check(fq_ival(q, 0))` (0061 item 6, `lower.cpp:13876`, the antecedent) | the antecedent `D`: `i` takes only values of its type | **inside** (unchanged) | `exists q :: range(i) && !E`: the bound variable ranges over its type; outside it would claim a witness for values of the slot that are no value of `i` |
| the class equalities `q_j == offset_of(base_j) + i + c_j` of a multi-class quantifier (item 6, T2) | the antecedent `D`: they bind the slot binders to `i` | **inside** | each `q0` determines every `q_j`; the existential has one witness slot per class, tied to `i` (`Q/h_a.vpr:48` has `q1 == offset_of(p_b__1) + (q0 - offset_of(p_a__0))` inside) |
| the trigger set `{ loc(block_of(X), q_j), ... }` | patterns | **kept, inert** | a pattern on a quantifier that occurs negatively is dropped by Z3 when it skolemizes it (section 4.2); Silicon accepts it (`Q/h_a.vpr` verifies); the positive clause's patterns are what the proof of `result ==> forall` uses |
| the obligation rows of `E` (framing, 0010 item 11's, per class) | separate asserts in `__wf`, `prior && guard ==> forall q :: range && path ==> o.cond` (`:13915-13975`) | **outside**, unchanged | they quantify over every `q` in range on `E`'s own path; they never mention `E`'s value (2.2). Not moved, not weakened |
| the trailing arguments' obligations (item 3, B1) | rows at the site, before the quantifier | **outside**, unchanged | evaluated once under the site guard `!L` |
| the guard `g` of `||` (`!L`) | the premise of `==>` | **outside** (the premise) | `L || !F` is `!L ==> !F` |
| `ForallArg` reads (the argument values) | the value of `args[k]`, once, outside the binder | unchanged | no polarity |
| the `__wf` assumed facts (a) type range of `hvq`, (b) scalar tie, (c) two parameters on one block, (d) keep (item 7) | `requires` of the `__wf` method over ghosts | unchanged (global facts about the heap model; (d) needs a `reads_range` atom in an `ensures`, which a `pure` function does not have) | they are hypotheses about locations, true in both polarities |
| the `ite` read chain, default `0` outside the held ranges | value term inside `E` | inside `E` (unchanged) | the default stands for "unframed"; the framing rows are what exclude the default from being read. A negation can make a default read a spurious witness only where framing fails, which the rows report |
| the `__wf` `prior` | assumed earlier clauses | the negated clause is **not** added (2.4) | one shape for the lint; fail closed |
| a multi-class quantifier's listed limit (item 6, `s45_b_t2_oneterm`: instantiated only where the program holds a term of every class) | incompleteness (a false alarm, never a proof) | moves to the **proof** of the negated clause (the helper's own proof must instantiate the assumed `forall` at both classes' ground terms); the **use** of the negated clause (skolem witnesses carry both terms) is unaffected | fail closed in both polarities |
| **Not added** by this design: no new conjunct inside the quantifier, no implication guard flipped | | | I add no row beside the quantifier |

So no row changes meaning under `!`: the two kinds (inside = domain, outside = rows) are kept apart exactly as the positive clause keeps them.

## 4. Triggers, skolemization, and the measurements

### 4.1 What Silicon/Z3 does with each use [R for the post-axiom, I for Z3's internal order]
* **The function's own proof** (the helper's body). Silicon consumes the postcondition with `result := body`; for `(!result) ==> (!forall ...)` it branches on `!result` and must prove `!forall`: the negated goal asserts the **positive** quantifier `forall ...`
  as a hypothesis with its trigger `{ loc(block_of(a), q0), loc(block_of(b), q1) }`, which Z3 instantiates by E-matching on the ground terms of the proof: the reads of the body at `i` (case `a[i] != b[i]`) and, in the case `!rec`, the skolem terms of the recursive
  call's `!forall(i+1)` (the callee's post-axiom instance holds `sk0, sk1`, so `loc(block_of(a), sk0)`, `loc(block_of(b), sk1)` are ground and match both patterns). Measured: the helper verifies in 5.7 s (baseline with only the positive clause 4.9 s).
* **A caller that learns the postcondition with `r` false.** The Viper function's post-axiom is `forall s, args :: {f%limited(s, args)} ... (=> (not result) (not (forall q0 q1 :: ... :pattern ...)))` (`Q/smt/logfile-00.smt2:10958-10962`). The negated `forall` is
  nested under the axiom's own quantifier: Z3 skolemizes it as a function of the axiom's variables (`sk0(s, args)`, `sk1(s, args)`), so an instance at an application carries a **witness term pair** whose `loc(...)` reads are ground. The
  quantifier's own patterns are not used for a negative occurrence (Z3 drops patterns of a quantifier it skolemizes); they matter in the positive clause and where a hypothesis `forall` (a loop invariant `forall(byte_same, s1, s2, 0, i)`) meets the witness: the witness' `loc` terms match the
  invariant's patterns and the instance refutes or proves what is needed. Confirmed in a hand-made caller: after `r := pf(a, b, i, n)`, in the branch `!r` Silicon proves `exists q0, q1 :: {...} i <= q0 - offset_of(a) && q0 - offset_of(a) < n && q1 == ... && a[q0] != b[q1]`
  (`Q/wit_a_exact.vpr`, 11.3 s), and rejects the same with `==` (`Q/wit_a_fail.vpr`) and with a witness below `i` (`Q/wit_a_fail2.vpr`): the existential is exactly the negation of the range `[i, n)`.
* **A caller with `r` true** (or any use of the positive clause): unchanged.

### 4.2 Measurements (Silicon 1.1, Z3 4.16, one run at a time, 3-4 other processes on the machine; wall seconds, `Q/runs.log`)
Files: the helper from `Q/qa/qa.vpr` (today's emitted Viper of the positive clause, `qa.c`, [R]) plus the converse by hand; `memcmp`/`strcmp` bodies are **the encoder's real output** of `Q/src/memcmp.c`, `Q/src/strcmp.c` (the C of item 14 with only the positive clause, which today's encoder accepts; it fails 115 s / 5 min without the converse, as expected) with the converse line added by `Q/gen.py`.

| program | form A `(!r) ==> !(forall)` | form B `forall ==> r` (S61) | baseline / twin |
|---|---|---|---|
| helper alone | 5.7 s verified (`h_a`) | 5.2 s verified (`h_b`) | positive clause only: 4.9 s (`h_0`) |
| helper, false converse (body `i == n`) | 1 error, postcondition at the converse (`h_a_fc`, 5.2 s) | 1 error (`h_b_fc`, 10.5 s) | |
| helper, false first clause (body `true`) | 1 error at the first clause (`h_a_fd`, 9.1 s) | | the positive row stays |
| helper, `__wf` with the converse's two rows added (`Q/genwf.py`) | verified 5.2 s (`h_a_wf`) | | |
| `my_memcmp` (real emitted body, item 14's contract) | verified 37.9 s, 36.2 s (`mc_a`) | verified 32.2 s (`mc_b`) | vacuity twin (`assert false` before `goto l_end`): 1 error, 44 s (`mc_a_vac`) |
| `my_strcmp` (both string atoms) | verified 38.3 s, 36.2 s (`sc_a`) | verified 39.9 s (`sc_b`) | vacuity twin: 1 error, 26.6 s (`sc_a_vac`) |
| `all_same` (a loop caller, invariant `i <= n && forall(byte_same, a, b, 0, i)`, `ensures r == bytes_equal(a, b, 0, n)`) | verified 13.9 s, wf rows added 14.1 s (`as_a`, `as_a_wf`) | 15.1 s (`as_b`) | without the converse: **not finished in 300 s** (`as_0`); vacuity twin 1 error (`as_a_vac`) |
| a caller `check(bytes_equal(a, b, 0, n) \|\| n > 0)` | verified 9.9 s (`cl_a`) | 9.3 s (`cl_b`) | verified **without** the converse too (8.5 s, `cl_0`: the function's body unfolds): this is no consumer test; `n > 1`: 1 error, 46.8 s; `check(bytes_equal(...))`: 1 error, 74 s |

S61's hand-written fixtures took 13.5 s and 17.2 s for the same `memcmp`/`strcmp`; the 2.7x is the real emitted body's rows (`ToBool(BoolToInt(.))` wrappers, the string rows), not the lift: the S61 fixture's own helper with form A is not measured. The **false-converse** twin and
the **vacuity** twins fail at their rows in both forms. Form A and form B are within noise of each other on every program: A is chosen for the reason in section 0.

## 5. Self-test cases I will add (`src/viper/selftest_cases67.inc`, `define_negq_cases()`, included and called beside `define_str_cases` in `selftest.cpp`) and the unchanged-outputs plan

Lowering cases (`lc`; each must-verify has a twin that fails at one row):
* `negq_zero_helper`: `all_zero(a, i, n)` (one class), requires `i <= n && reads_range(a, n)`, ensures `!r || forall(zero_from, a, i, n)` and `r || !forall(zero_from, a, i, n)`, recursion from the front, measure `n - i`: verifies; its `__wf` has the negated clause's two rows' counterparts.
* `negq_zero_converse_false` (body `i == n`): one `postcondition` error at the second clause. `negq_zero_first_false` (body `true`): one error at the first clause (the positive row is untouched).
* `negq_same_helper` / `negq_same_converse_false`: the two-class (two pointer) form of the real helper (the multi-class binder `q1 == ...` inside the negation).
* `negq_unframed_read` (`permission`): the converse alone (no positive clause), `E` reads `a[k]` for `k <= n` over `reads_range(a, n)`: one `permission` error at the quantifier's site (the `ensures` clause), note at the read; its twin is `negq_zero_helper` with `k < n`. Proves the row exists under `!` and is asked for every `k` of the path.
* `negq_guard_formal` (`n <= 0 || !forall(zero_at, a, 0, n)` as the only clause of `requires n > 0 && reads_range(a, n) && a[0] == 1`, body `true`): verifies (the witness is `k = 0`); `negq_guard_formal_fail` (`a[0] == 0` instead: the claim is not provable): one `postcondition` error. Shows the guard is a plain condition and the quantifier is evaluated under it.
* `negq_two_clauses_order` (the negated clause first, then a positive one): verifies; its Viper has `!(forall` on exactly one line (a text check in the case: no `!(forall` in any `assert` of `__wf`, 2.4).
Rejection cases (`rh`, each names the refused shape; all are `check_program` refusals):
`negq_rej_requires` (a `pure` function's `requires`, `L` a formal condition), `negq_rej_verified_ensures` (a function with a body), `negq_rej_alone` (`!F` as the clause), `negq_rej_under_and` (`(L || !F) && c`, option W off), `negq_rej_left` (`!F || L`),
`negq_rej_double` (`L || !!F`), `negq_rej_nested_right` (`c || (L || !F)`), `negq_rej_eq` (`L == !F`), `negq_rej_arm` (`c ? !F : L`), `negq_rej_under_and_right` (`L || (c && !F)`), `negq_rej_left_has_forall` (`F || !F`), `negq_rej_check` (a `check`).
Accepted as a chain: `negq_chain_ok` (`r || c || !F`, `L = r || c`).
The `internal_error` backstop of `unary()` cannot be reached from a program that passed `check_program`; it is read, not tested (every self-test lowering case goes through `check_program` first).

**Old outputs unchanged** (`no existing program's Viper changes`): by construction, the new text is printed only for a function whose clause matches `negated_forall` in the accepted position (`binary()`'s new branch and `unary()`'s Not-over-Forall check do nothing for any other expression, and
`wf_method`'s prior filter does nothing without a negated quantifier). Proof after the change: (1) `cerastes-vir-selftest` over the old cases before and after, every `.vpr` and `.map` byte-identical (`diff -r`); (2) `scripts/regen_vpr.py` over the test corpus on the frozen baseline `build/m4.6/s3/base/` and on the new build, `scripts/vprdiff.py`:
every old test's Viper identical; (3) the refusal pins that exist today (`tests/memory/negative/forall_reject_not.c` etc.) keep their lines and tags.

## 6. What the other parts need from this design

* **edg-backend (`part-q-encoder.md`)**: no new Builder API. The encoder builds `b_.binary(LOr, a, b_.unary(Not, F))` (and, in C23, the `bool_to_int`/`as_bool` wrappers it already builds) when its own twin of 1.2 holds, and rejects every other `!forall` as today. The accepted position at depth 0 only (not under `&&`), `ensures` of a `pure` function.
  Spelling in both modes: `cerastes_forall`. The refused shapes keep today's text.
* **lint-owner (the 2nd task of `lint-owner-1.md`)**: the new text appears on **one kind of line**: a `pf_` Viper function's `ensures`, `GUARD ==> (!(forall q0: Int[, q1: Int] :: { loc(block_of(X), q0)[, loc(block_of(Y), q1)] } ANTECEDENT ==> BODY))`, where `GUARD` is the lowered `!L` (`(!result)` for `r`) and the quantifier obeys the existing user-quantifier shape (item 11).
  The lint today refuses it exactly where expected [R]: `Q/lint/h_a_wf.vpr:48: forall outside decision 0061 item 11: a user quantifier is a clause of its own (... under at most a guard g ==>)` (`contract_line_verdict`, `scripts/lint_viper.py:13237-13244`; the positive control `Q/lint/qa.vpr` and the two copied `__wf` rows pass). Nothing else in the Viper changes: no `!(forall` in `__wf` (2.4), none in a method, none in an `assert`.
* **test-mutator (`part-q-tests.md`)**: P10 `r || c || !F`: accepted. P11 / N18 (`(!r || F) && (r || !F)` in one clause): refused, a pin (option W off); right-nested `c || (r || !F)`: a pin. N8 (unframed): `error permission` at the **line of the `ensures` clause that holds the quantifier** (the site; note at the read inside the quantified function) (`fq_site_meta`, `lower.cpp:13754`); category `permission`.
  The consumer test that needs the converse is the `all_same` loop shape (`Q/src/allsame.c`: 13.9 s with the converse, not finished in 300 s without), not a `check(eq(...) || n > 0)` (verified without it: the body unfolds, `Q/cl_0.vpr`).

## 7. Implementation plan after `GO-Q` (files, in order)
1. `src/vir/vir.h`, `vir.cpp`: `negated_forall()` (+ the shared `bool_core`).
2. `src/vir/check.cpp`: `mark_forall_positions(neg_ok)`, `neg_ok_nodes_`, `accepted_neg_forall_`, the `Unary` case, `forall_node`; comment tied to this design.
3. `src/vir/lower.cpp`: `neg_site_`, `binary()` LOr branch, `unary()` backstop, `wf_method` prior filter.
4. `src/viper/selftest_cases67.inc`, `selftest.cpp` (include + call); run the self-test (old `.vpr`/`.map` byte-identical; new cases one at a time on Silicon).
No change to `emit.cpp`, `lowered.*`, `prelude.*`. Joint build with the edg-backend through the orchestrator (the VIR half has no dependency on the encoder's half: `Builder::unary` and `Builder::forall` exist).

## 8. Record text (draft for the orchestrator; 0061 item 1's M4.8 row, item 3, item 7; 0075 item 14)
"**The negated quantifier (question 597).** In the `ensures` of a `pure` function (no predicate, no getter), a clause that is exactly `L || !cerastes_forall(f, ...)` with `L` holding no quantifier is accepted (amends 0061 item 1's M4.8 row and item 3's positions for that one position;
every other `!forall`, `r == forall(...)`, and the same shape elsewhere stay refused with their pins). Lowering: `!L ==> !forall q.. :: D(q) ==> E(q)`, `D` (the bound variable's type range and, for several read classes, the equalities binding the slot binders) inside the negation, every obligation of `E` and of the arguments a separate row over every `q` of `D` on `E`'s own path under the guard `!L` (the rows of the positive clause, unchanged;
none asked only where `E` holds). `__wf`'s `prior` does not take the negated clause. The Viper function's post-axiom carries the negated quantifier, which Z3 skolemizes (a witness pair for a caller whose result is false); the proof of the clause instantiates the positive quantifier by its trigger.
Measured: helper 5.7 s; `memcmp`, `strcmp` bodies of item 14 about 37 s; vacuity and false-converse twins fail at their rows."

## 9. Risks and what I did not check
* The C23 round-trip shape `Not(ToBool(BoolToInt(F)))`/`ToBool(BoolToInt(Not(F)))` is read from the encoder, not seen in a dump [I]; the first joint build shows it (an `internal_error` from `unary()` or a `check_program` refusal, never wrong text).
* `scripts/lint_viper.py`'s other rules over the new `ensures` line (the map entry, the `postcondition` check) beyond the one refusal quoted: not run past that verdict.
* The `__wf` rows of the negated clause were not emitted by the real lowering (hand-copied rows, `Q/genwf.py`); the real ones come with the build. The hand-copied ones are identical to the positive clause's in everything but the guard (`(!res)` for `(!(((!res) ? 1 : 0) != 0))`), by `forall_expr`'s construction.
* Timings are single runs on a loaded machine (load 3-6): +-15 % noise (`mc_a` 37.9/36.2, `sc_a` 38.3/36.2).
* Silicon's per-function behavior is measured for the helper's shape (one and two read classes, `char`/`size_t`); other cell fields (`uchar`, `int`) share the lowering and are the test-mutator's P2/P3.

# Design 668 (question 668): a parameter's place lent to a callee beside a held group

Author: il-analyst-668, M4.6 session 9, phase 1 (design only; nothing under `src/`, `scripts/`, `tests/` was edited). [R] = read in code or
output I produced this session (file:line or command); [I] = inferred. `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`,
`S=$W/build/m4.6/s9`. Scratch and evidence: `$S/668/` (`p/` C probes, their `.out` and kept `.vpr` from `$S/frozen/base/cerastes verify
<f> --keep-vpr=<f>.vpr`; `e/` hand-edited Viper and Silicon output `e/*.vpr.sil`; `tools/sil.sh` runs Silicon like the driver does,
`-Xss128m ... --numberOfParallelVerifiers 1`, foreground; `scan/scan1.py`, `scan2.py` scan `$S/base/vpr`). Every "exit 3" below is the frozen
baseline `e27bfed6`; every "Silicon verifies" is Silicon (1.1-SNAPSHOT 6b540aa4) on the Viper text I hand-edited to what the design emits.
Silicon runs: sequential, one at a time (share 2). No process of mine is running.

## 0. Outcome

* **Cause CONFIRMED and located.** The lowering lends a place of the caller (`call_atoms`, step 4 "the amounts", `lower.cpp:18863-18960`) the
  amount `m = perm(lvloc(block_of(root)).lv)` (and, for a `reads` cell, the least with `perm(P.v_f)`, `perm(P.d_f)`), capped in a literal holder
  by `write / (L + 1)`. `perm` of a field sums every chunk whose receiver MAY be the same term (decision 0075 item 8: nothing says a
  parameter's block is not a literal's or a read-only global's). In the model where they are one block `perm` already contains the group's
  share, but Silicon's exhale of the callee's precondition consumes only from the chunk whose receiver it can prove equal: the place's own
  chunk (`amt_0`). So the lend can exceed the place's own chunk. Proof by experiment (below, 1.3): the unchanged Viper of D2's `int_cell`
  verifies once `amt_0 >= write / 4` is assumed (`inhale`, probe only) and fails once `amt_0 >= write / 5`: the lend is `min(t, write/2)/2 =
  write/4`.
* **Fix (the form of 657's).** In a function that holds a group, for a lend of a **formal's own place** (the call's argument, as written, is an
  unassigned parameter's copy or an `ElemAddr` / row / `MemberAddr` chain over one), the place's own amount replaces `perm(..)` in the lent
  amount: `perm(X) - T1 - T2 ...`, one term per held group, in `held_group_rows` order, `Tk = ((lvloc(block_of(X)) == lvloc(Gk)) ? Sk : none)`
  (liveness); for a `reads` cell of a group's field also `perm(X.v_f)` / `perm(X.d_f)` less `((block_of(X) == Bk && first_k <= offset_of(X) &&
  offset_of(X) < first_k + count_k) ? Sk : none)`. The terms are the ones 657 already writes for the snapshots (`place_live_snapshot`,
  `place_cell_snapshot`, `lower.cpp:13658-13690`), so the same helpers serve.
* **Byte identity holds, for the whole suite, by construction and by scan** (section 3): the new text appears only for the shapes that exit 3
  today; `reads_range`, string, `argv`, local, heap, global lends keep their Viper. One decision for the owner is NOT needed: no stop rule trips.
  Two non-obvious predicates keep identity (3.2): a `reads_range` lend whose caller holds a read amount of the same field, and a `reads` cell
  whose field matches no held group while the caller holds `reads`, are already bounded by the caller's own amount and keep their text.
* **Scope: D2, A2 and item 9's parenthesis** are built; pinned (fail closed, M8): a lend of a place that is not the caller's formal as written
  (a pointer local copy `int *r = p; set(r)`, a loaded pointer, a global pointer, a struct-member array part), the same-call pair "a local cell
  and a formal's range" with no group (the orchestrator's `plain_b.c`/`plain_d.c`: DIFFERENT limit, section 9).
* **Expectation changes:** no test's verdict or Viper changes (none can pin an exit 3: `tests/README.md` "3 tool failure: always a failing
  test"); one user-doc sentence changes (`doc/modules/ROOT/pages/memory.adoc:1783-1786`); the record's "Listed limits" sentence is rewritten;
  the 12 `mb_beside_*` cases and the 52 tests of question 657 keep verdict and Viper (4.2).
* **The lint needs one pass** (`lint_held_lends`, the lend's twin of `lint_held_snapshots`): section 6.

## 1. Where the lent amount is written, the Viper of each failing case, why

### 1.1 Code

`call_atoms` (`lower.cpp:17983`, `std::vector<E> call_atoms(const Expr& e, const Function& callee, ...)`), step 4, lines 18863-18960 [R]:

* range atom (`x.range`: `owns_range`, `reads_range`, the string atoms): `E m {live_perm(x.root)}` (18871) is the liveness cell's `perm`;
  `reads_range` where `!from_literal` takes the least over the first slot's `v`/`d` of every leaf and the caller's own read amounts
  `amount_name(j)` of every field the range holds (18874-18899, the `held`/`caller` loop at 18885-18898), `m = ite(count > 0, least, m)`;
  then `m = literal_lend_cap(m, bind, from_literal)` (18901) and `amounts.push_back(bind(perm_div(g ? ite(g, m, write) : m, n + 1)))`.
* cell atom (`Owns`, `Reads`): `E m {live_perm(x.root)}` (18906); for `Reads` `least` = min over every cell of `value_perm(c.recv, c.type)`,
  `flag_perm(c.recv, c.type)` (18912-18913) (plus array parts), `m = min_perm(least, m)`; `m = literal_lend_cap(m, bind, false)` (18947);
  `amounts.push_back(am)`, bound to a local only when the site has arrays.
* `literal_lend_cap` (13408): in a function that holds a literal, `min_perm(bind(m), literal_share())`; a function that holds only a read-only
  global gets `m` unchanged (inline, repeated five times in the asserts and the call).

### 1.2 The Viper of the failing cases (baseline, `$S/668/p/`)

* **D2 `int_cell`** (`cell_beside_lit.vpr` lines 114-119 of `f_int_cell`; the same in `a1_int_cell_lit.vpr`): `owns(*p)` lent to `set`, a literal in the body:
  ```
  t__0 := perm(lvloc(block_of(v_p__0)).lv)
  assert none < (((t__0 < (write / 2)) ? t__0 : (write / 2)) / 2)
  ...
  f_set__0(v_p__0, ((t__0 < (write / 2)) ? t__0 : (write / 2)) / 2)         // Silicon: precondition of f_set__0 might not hold,
                                                                            // insufficient permission to access lvloc(block_of(v_p__0)).lv
  ```
  `set`'s exhale takes `acc(lvloc(block_of(p)).lv, write/4)` from the chunk of `amt_0`; the formula is `write/4` when `p` may be the literal's block.
* **D2 `pointer_cell`** (`const char **pp`, `owns(*pp)`, `clear(pp)`): same shape on `v_pp__0` (error at `program.vpr@215.3`, `cell_beside_lit.out`).
* **`lit_back.c:39`**: `put(slot)`, `slot` an `owns(*slot)` of `const char **`, same shape (`lit_back.out`: "internal check ... `put` ... lvloc(block_of(v_slot__0)).lv";
  the five `lifetime`/`pointer-comparison` errors beside it are the file's own, lines 10-24).
* **A2 `rows_fit`** (`rows.vpr`): `strcpy(m[0], "abc")`, `m: char (*m)[4]` under `owns_range(m, n)`. Dest is `t__3 := loc(member(loc(block_of(v_m__0),
  offset_of(v_m__0) + 0), 0), 0)`; `member_lv` (prelude, `lvloc(member(r,k)) == lvloc(block_of(r))`) makes `lvloc(block_of(t__3)) == lvloc(block_of(v_m__0))`,
  i.e. the formal's own chunk. The lend is `t__6 := perm(lvloc(block_of(t__3)).lv)`, `t__7 := ((t__6 < (write / 3)) ? t__6 : (write / 3)) / 3`,
  call `f_strcpy__7(t__3, t__1, t__0, t__5, t__7)`: "insufficient permission to access lvloc(block_of(t__3)).lv (program.vpr@305.3)". The literal source's lend `t__5`
  is from the literal's own chunk and is fine.
* Item 9's parenthesis, all measured exit 3 on the baseline (`p/*.out`): `owns` char cell `a5`; `owns_range` `a6`; the same in a loop `a7` (range), `a8` (cell);
  `reads(*p)` char cell, `b7` (no loop), `e1` (loop); `owns(*p)` struct `c5`; two cells `swap(p, q)` `g6`; `fill(p + 1, n - 1)` `g2`; `seta(&s->a)` `g4`;
  the callee holds another literal `g7`; `strcpy(m, "abc")` into a range parameter `g8`.
* **Read-only globals fail too** (not in the brief's list; the listed limit says "beside a literal"): `static const int K[2]` read with a variable
  index plus `owns(*p)` `b3`, `owns_range` `b4`, `reads(*p)` int `b5`, loop forms `e2` (reads, int), `e3` (owns). All exit 3 (`p/b3..b5.out`, `p/e2,e3.out`).
  (A first probe `a2_int_cell_ro.c` verified only because `K[0]` folds to 1 and the function holds no group: `p/a2...vpr` has no `lvloc(GB_K__0())` row. Not evidence.)
* **Shapes that verify today beside a group** (their Viper must not change): `reads(*p)` of an int beside a char literal `b6`; `reads_range` of an
  int `b8` and `c4` (char beside a char literal), beside a const array `b9`; a local cell `c6`; `heldgroup_loop_callee_keeps.c` (suite).

### 1.3 Why the cap counts the group's share (the model), with the experiment

In a model where `block_of(p)` equals the literal's block, `perm(lvloc(block_of(p)).lv)` is `amt_0 + w` (`w` the group's share), because the group's
chunk `acc(lvloc(block_of(LIT_1())).lv, w)` has an equal receiver there. The lend takes `min(perm, w)` (cap) `/ (n+1)`: `w/(n+1)` or more than `amt_0/(n+1)` when `amt_0 < w`. Silicon's
exhale of `acc(lvloc(block_of(p)).lv, lent)` draws from the chunk it can prove equal, the place's own (`amt_0`); the group's chunk is a different
term it cannot prove equal, so it is not consumed (it is how 657's snapshot failed too: `design-l1.md` section 1).
Experiment `$S/668/e/a1_inh*.vpr.sil` (the unchanged `a1` Viper with one `inhale` inserted before the lend, probe only): `inhale amt_0 >= write / 2`
verifies, `>= write / 4` verifies, `>= write / 5` fails ("insufficient permission to access lvloc(block_of(v_p__0)).lv"): the lend is `write/4`.
For a read-only global there is no cap (`literal_lend_cap` returns `m`), the lend is `perm(..)/2` = `(amt_0 + write/2)/2`: fails when `amt_0 < write/2` (`b3`).
For a `reads` cell of the group's field the `v` and `d` perms are inflated the same way (`b7`, `b5`).

## 2. The fix

### 2.1 What is subtracted, where

Let `H` be the held groups of the function in `held_group_rows` order (`held_groups(*fn_.f)`, `lower.cpp:13626`: read-only globals by id, then literals by id;
`HeldGroup{lv, share, block, first, count, sfx}`). For a site `x` of the call whose lend is "own-amount" (2.2):

* `own_live(R) = perm(lvloc(block_of(R)).lv) - T1 - ... - Tn` over all of `H` (left-nested, one parenthesis per extra term, as `place_live_snapshot` builds it:
  `low::bin(Sub, amount, ite(Eq(live_cell(R), h.lv), h.share, no_perm()))`), `R` the site's root as the lend already names it (`x.root`, or the bound
  local of a range atom).
* `own_cell(C, f) = perm(C.v_f)` (`d_f` for the flag) `- T'1 - ...` over the groups of `H` with `h.sfx == cell_suffix(c.type)` only,
  `T'k = ((((block_of(C) == Bk) && (first_k <= offset_of(C))) && (offset_of(C) < first_k + count_k)) ? Sk : none)`, exactly `place_cell_snapshot`'s term.
  (Refactor `place_cell_snapshot` to take `(recv, type, suffix, flag, held)` so the two share one body; its text must not change: object-identity check.)

Where they replace `live_perm`/`value_perm`/`flag_perm` in `call_atoms` step 4:

| site | replaced |
|---|---|
| range atom, own-amount | `E m {live_perm(x.root)}` (18871) becomes `own_live(x.root)`. Everything after is unchanged: `least` (first-slot `v`/`d`, caller read amounts), the `ite(count > 0, least, m)`, the cap, the division. |
| `Owns` cell atom | `E m {live_perm(x.root)}` (18906) becomes `own_live(x.root)`. |
| `Reads` cell atom, field matches a held group | 18906 as above, and `v`, `d` of every cell (18912-18913) become `own_cell`. |
| `Reads` cell atom, no matching field, caller holds an `owns` atom on the formal | 18906 only. |

Nothing else changes: the cap `min(bind(m), S)` (so a literal holder binds the own amount once, as `t__N := perm(..) - T1` followed by the cap on the local; a read-only
holder keeps the amount inline, no new local: the lint needs this, section 6), the division by `n + 1`, the `none < amount`, `amount < write` rows (each is the
fail-closed row for a non-positive own amount), the pairwise "sum of lends at one cell" asserts (`assert perm(L1) >= t5 + ((L1 == L2) ? t7 : none)`: smaller amounts), the call.

Exact Viper (the texts I verified by hand, `$S/668/e/`):
```
t__0 := perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)           // a1, a5, e4 (literal, cell)
t__2 := perm(lvloc(block_of(t__0)).lv) - ((lvloc(block_of(t__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)               // a6, a7, g2 (owns_range)
t__6 := perm(lvloc(block_of(t__3)).lv) - ((lvloc(block_of(t__3)) == lvloc(block_of(LIT_1()))) ? (write / 3) : none)               // A2 rows (strcpy dest)
f_set__0(v_p__0, (perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(GB_K__0())) ? (write / 2) : none)) / 2)   // b3, e3 (read-only global, inline)
t__0 := (perm(lvloc(block_of(v_p__0)).lv) - ((.. == lvloc(block_of(LIT_1()))) ? (write / 3) : none)) - ((.. == lvloc(block_of(LIT_2()))) ? (write / 3) : none)   // g7 (two groups)
reads(*p) char beside a literal (b7, c3, e1): every perm(v_p__0.v_schar), perm(v_p__0.d_schar) in the least becomes
   (perm(v_p__0.v_schar) - ((((block_of(v_p__0) == block_of(LIT_1())) && (offset_of(LIT_1()) <= offset_of(v_p__0))) && (offset_of(v_p__0) < (offset_of(LIT_1()) + 4))) ? (write / 2) : none))
   and perm(lvloc(block_of(v_p__0)).lv) becomes (perm(lvloc(block_of(v_p__0)).lv) - ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none))
```
(The printer's parenthesization of a `Sub` operand inside `<`/`?:` is the emitter's; my hand text parenthesizes a `Sub` where it is an operand. The lint rewrite in 6 reads the
emitter's text, so the code owner must pin the exact printed form in a self-test `has` line, as `mb_*` did.)

### 2.2 The positive identification (when the substitution applies)

All of: (a) `!held_groups(*fn_.f).empty()`; (b) the site is a plain `requires` atom of the callee: `x.site->via.empty()`, `x.site->path.empty()`, `!x.synth`, `!site_has_arrays(*x.site)`,
`param = site_key(*x.site)` in `[0, e.args.size())` and not global; (c) **the argument `e.args[param]` is a formal's own place**: after stripping `ReportAt`, a chain of `ElemAddr`
(also the row chain of `row_base(a).kind == RowBase::Kind::Param`), `MemberAddr` and a constant/variable offset, whose root is a `Local` with `var->is_param_copy`
and `fn_.assigned_params.count(var->param_index) == 0`, or a `Formal`; a helper `formal_rooted(const Expr*)` next to `literal_rooted` (13697), the same walker
style; (d) the kind/shape predicate:

| callee site | condition for own-amount | what is replaced |
|---|---|---|
| `Owns` (cell, struct) , `OwnsRange` | always | liveness |
| `Reads` cell | some held group has `sfx == cell_suffix(c.type)` of a cell of the site | liveness and every `v`, `d` |
| `Reads` cell | no such group, and the caller has a requires site on the same formal (`atoms_of(*fn_.f).sites[j]`, `j < nreq`, `site_key == param_index`, `via`,`path` empty) of kind `Owns`/`OwnsRange` | liveness only (the caller's `v`/`d` are `write`, the liveness is the only inflatable term: probes `c2`, `c3`) |
| `Reads` cell | otherwise (caller holds a `reads`/`reads_range`, no matching group) | none: the least already contains the caller's own `v`/`d` amount (probe `b6` verifies today) |
| `ReadsRange` | the existing caller loop (18885-18898) found NO read site sharing a field (the least has no `amt_j`) | liveness (first leaf `m`, the else branch `m`) |
| `ReadsRange` | it found one | none: lend is `<= amt_j` (probes `b8`, `b9`, `c4`, suite `heldgroup_loop_callee_keeps`, `main_args_loop_literal_callee_keeps`) |
| array parts (`x.synth`, `site_has_arrays`), `via` non-empty, path non-empty, `from_literal`, a literal-rooted, local, heap, global or loaded root, a pointer local copy of a formal | none | unchanged text, whatever it verifies today |

Why a pointer local tied to a literal must stay out: its root IS the group (`const char *q = "abc"; get(q)`, suite `lit_reads_star_param_pointer_local.c`); its
`lvloc` equals the group's in every model, so the subtraction would lend `perm - S = 0`. `formal_rooted` is syntactic: the formal's chunk is the contract's, never a group's.
The decision `bounded` (ReadsRange) must be computed before `m` is first built (the existing caller loop moves above 18871 or is evaluated twice).

## 2.3 Soundness

Claim: in every model, the amount lent for a formal's place is no more than the part of the caller's permission that is the place's own, never negative, and the call
creates no permission.

1. `perm(lvloc(B).lv)` is, symbolically, `sum over chunks c of ite(receiver(c) == lvloc(B), amount(c), 0)` (Silicon's `perm`). The group chunk of `Gk` contributes exactly
   `ite(lvloc(B) == lvloc(Gk), amount_k, 0)` with `amount_k <= Sk`: it is inhaled at `Sk` in the function's `requires`, and nothing ever returns more than the share
   (a callee that holds a group returns it in `ensures`, at `Sk`; record 0075 item 8, "nothing ever hands out more"). So `perm - sum_k ite(.., Sk, none) <=
   perm - sum_k ite(.., amount_k, 0)` = the sum over the non-group chunks that may equal the term. Hence **own `<=` the non-group chunks' total, in every model**, and
   the lent amount, a monotone function of own (`min`, `/ (n+1)`, the cap), is `<=` what the non-group chunks hold. The place's own chunk, the one Silicon
   consumes from, is one of them. Same for `perm(C.v_f)`, `perm(C.d_f)` with the quantified group rows `acc(loc(Bk, k).v_f, Sk)` for `first_k <= k < first_k + count_k`
   (the same terms as 657's B-V, which the Audit L1 passed).
2. Pointwise the new amount is `<=` the old one (`own <= perm` since every `ite` is `Sk` or `none` and `Sk > 0`... the subtrahend is non-negative): **nothing new is lent
   in any model**; in the models where the cells differ the term is `none` and the amount equals today's text's value. So every call that verified before still lends
   no more than before. A smaller lend is sound (record 0075 item 10 (i): the callee gives back what it was lent; a keeping callee keeps less, the caller holds more).
3. A non-positive own amount (the function does not hold the share it subtracts, or the place's own chunk is empty) makes `none < amount` (the call's own row,
   `add(nullptr, low::bin(BinOp::Lt, none, amounts[i]), m)`, the loop right after step 4) fail: a `permission` error, fail closed. The group chunk cannot be absent in a verifying function: every
   holder returns its groups in `ensures`, and the trusted `abort`/`exit` end a path with `ensures false`. [I] a path that never returns after a callee consumed part of
   a group (a keeping callee: then the function's own `ensures` fails) is the only way to a negative `own`; it fails anyway.
4. Soundness does not rest on Silicon agreeing with `perm`: the exhale at the call is Silicon's own check; our amount only decides how much to ask for. The lint (6) is
   hygiene (the shape of an amount), as for 657's snapshots.
5. Real alias, callee keeps the cell: `p` really is in the literal; `keep(p)` requires `owns(*p)`, no ensures. The caller then holds `own - lent`, the postcondition needs
   `amt_0`: the end-of-body assert `perm(lvloc(block_of(p_p__0)).lv) >= amt_0` fails in the unaliased model (and in the aliased model the group's share cannot be consumed
   to cover it: the chunks are separate and the exhale of the group's own row comes after). Verified by hand: `e/d1.vpr.sil` (owns int cell, keeping callee) "Assert might fail.
   Assertion perm(p_p__0.v_int) == write might not hold" (the user's `permission` at the return, as the no-literal twin `p/d1n_keep_cell_nolit.out`), `e/d3` (range) one
   error, `e/d4` (`reads(*p)` char, keeping callee) two errors, see 8 (a second, aliased-model error is an unmapped "Postcondition might not hold" = internal check beside the user error).
   Callee also holds the group: `e/g7.vpr.sil` (callee `get` names another literal; own amount two terms): no precondition error, only the probe's own overflow rows.

## 3. Byte identity

### 3.1 Scan of every Viper the suite writes (baseline, `$S/base/vpr`, 12191 files)

`scan/scan1.py`/`scan2.py` list, per method that holds a group, every `t__N := ... perm(lvloc(block_of(R)).lv) ...` lend and classify its root `R` (`scan1.out`, `scan2.py c23`):
239 literal-rooted, 53 global-rooted, 39 pointer-local-rooted (`v_q`, `t__ := v_p` of a local, `loc(member(..v_m..))` of a LOCAL array) and **3 formal-rooted: `tests/memory/heldgroup_loop_callee_keeps.c`, `negative/heldgroup_loop_consume.c`
(`reads_range`, caller `reads_range`) and `negative/const_array_string_arg_lend_conflict.c` (a string argument)**; the entry-point lends (`main_args_loop_literal_callee_keeps`, `..._consumes`:
`take(argv, argc)`, `reads_range`, caller's entry atom) are `reads_range` too. Under 2.2 every one of these is `ReadsRange` with a caller read site, or a string argument lent from the group
(`from_literal`): unchanged text. `c++20` copies are the same shapes. [R] for the scan; [I] that it is exhaustive for the doc examples (same `vpr` tree).

### 3.2 Why each class keeps its text

| class | why |
|---|---|
| `reads_range` lend, caller holds a read site of the field (the 657 tests) | `bounded`: no change |
| a string argument, a lend from a literal as written (`from_literal`), `lit_reads_star_param_pointer_local` | not `formal_rooted` |
| `argv` (the entry): the entry's atom is a `reads_range` site | `bounded`; and the entry's group rows come from `program_start` |
| a function holding no group | `held_groups` empty, text as today (every function of a program without a literal or a read-only global) |
| local, heap, global place | not `formal_rooted` |
| `reads(*p)` beside a group of ANOTHER field, caller `reads` (`b6`) | none |
| the loops of 657 (`kl`, `kv`, `kd`) | the loop snapshot code is untouched |

Programs whose Viper changes: exactly the shapes of 2.2 that exit 3 today (a `lendgroup` probe verifies after, exits 3 before). Because exit 3 is "always a failing test" (README)
no test, doc example or golden can contain one: expected regeneration diff against `$S/base/vpr`: empty (also `.map`, which only changes in the programs that change). To be run by the
code phase (`scripts/regen_vpr.py` + `scripts/vprdiff.py`), as 657's `il-analyst-l1-report-2` item 2 did.

## 4. Expectation changes

4.1 Pins of this limit. [R] `grep` of `tests/`, `doc/`, `internal/decisions`, `plan.md`, handoff, status, notes, `src/`, `scripts/` for "lent amount", "cap counts", "question 657", "668":
no test pins it (a test cannot: exit 3 fails whatever it expects). Text that names it, to change: (a) record 0075 item 9, the "Listed limits" sentence (8); (b)
`doc/modules/ROOT/pages/memory.adoc:1782-1786` ("Known limits end in a tool failure ...: a function that reads a literal (or calls one that does) and lends a place of its own
parameter (such as `cerastes_owns(*p)`) to a callee, and in a loop beside a literal a `char` cell, a read place or a range of a parameter, or a place reached through a loaded or global pointer"):
after 668 the first clause and, per 657 (already built), the loop clause for a formal's `char` cell/read place/range are stale; what stays: a place reached through a loaded or global pointer (in a loop
or lent), a pointer local copy of a parameter lent beside a group, an array part. The doc owner rewrites the sentence (doc example rule: every example is a test; none is added there, the new positives
are `tests/memory`); (c) the comment at `src/viper/selftest_cases72.inc:1-4` and the `part-c` comments at `lower.cpp:13401-13407` ("the lowering cannot tell which pointer is in a literal") get one sentence naming the formal case.
`doc/` has no other page naming it (`grep "beside a literal"`: only memory.adoc).

4.2 The 12 `mb_beside_*` cases (`selftest_cases72.inc:508-549`: 6 `lcv` cases x their `_vacuity` twin) [R]: their program is a local cell, a heap place or a global read in a loop, no call lends a formal;
`beside_check` pins `lacks("? (write")` and the plain snapshot line. Under 2.2 (c) the heap form's `free(p)` and `malloc` calls have no formal-rooted argument. **Verdict and Viper unchanged.**
Question 657's 52 tests (23 `tests/memory/{main_args,heldgroup}_loop_*` + 29 negatives): the only calls are `take(p, n)` / `take(argv, argc)`, `reads_range` with a caller read site (the four
files in 3.1): unchanged. No `mb_*` case (`mb_range_lit_consume`) changes: the range-consume twin's callee is a `reads_range` lend.

4.3 Nothing else in the suite changes verdict; the harness self-test and the lint's fixtures are untouched except by 6.

## 5. Scope

Built: a formal's cell (`owns`/`reads`, scalar, pointer, struct), `owns_range`, rows (`m[0]`), an offset (`p + 1`), `&s->a` (a member of a formal's struct: root chain `MemberAddr`),
`strcpy(m, ..)` into a range parameter, each beside a literal or a read-only global, with or without a loop of 657, and the owns-to-reads lends (`c1`, `c2`, `c3`). Hand-verified under Silicon: list in 7.
Pinned, unchanged behavior (fail closed, home M8), each one probe for the test-mutator:
* a pointer local copy of a formal lent beside a group (`int *r = p; set(r);`, `p/c8_owns_cell_assigned_lit.c`: exit 3 `lvloc(block_of(v_r__3)).lv`): the lowering has no "local tied to a formal"
  analysis (only the encoder's string-root chain, `encode.cpp:22144`, item 6 (iv)); a pointer local tied to a literal has the same lvloc as the group in every model (the subtraction would lend
  zero), and the lowering cannot tell the two apart without a flow analysis. **Offered as an owner option (prefer completeness):** a `formal_rooted` that follows a never-assigned initializer
  chain of pointer locals as 0075 item 6 (iv) does, cost one encoder-side marker or a VIR walk and the same lint pass; not built here.
* a place reached through a loaded pointer (`c9`, `set(*pp)`: exit 3) or a global pointer: do NOT come along (657's "listed limit" is the loop snapshot of such places, untouched; the lend of
  `*pp` is a derived-key root, `site.via` non-empty): stay exit 3.
* array parts (a struct with an array leaf, `owns(p->a)`), `via` places, `x.synth`: unchanged.
Answer to the brief's question 5: the loaded-pointer and global-pointer places of 657's listed limit **stay** (they are not formal's places; the lend form of `c9` is a third site of the same kind).

## 6. The lint (record 0067)

A lend amount feeds the callee's ghost `amt`; every Perm local assigned arithmetic is refused today ("a snapshot is `perm(...)`, `none`, `write` or a conditional of those, never arithmetic",
`lint_viper.py` `lint_perm_locals`, and `perm_value_ok`/`range_amount_dividend_ok` for the amount quotient). The new text is arithmetic inside a lend amount, so **the lint refuses it as
emitted** (to be confirmed by the lint-owner by running `scripts/lint_viper.py` on `$S/668/e/*.vpr`; I did not run the lint, one JVM each, outside my share).
Need: `lint_held_lends(src, decls, add)`, beside `lint_held_snapshots` (21088), returning a `HeldLends` whose `view(src)` is applied at the same hook (21269-21270), BEFORE `lint_perm_locals`
builds `cap.locals` and before the amount rules read the line:

1. For each method with a body that holds groups (its `requires` rows `HELD_LIVE_ROW_RE` for the liveness cells and `HELD_CELL_ROW_RE` for the value cells, read from the METHOD's requires, in row order; not the
   loop's invariants), find in every statement line (a `t__N := ...` assignment, an `assert`, a call argument) the sub-expressions of the forms
   `(perm(lvloc(block_of(X)).lv) - T1 [- T2 ...])` / `perm(..) - T1 ...` (liveness; `Tk = ((lvloc(block_of(X)) == lvloc(Gk)) ? (Sk) : none)`) and
   `(perm(C.v_f) - T'1 ...)`, `perm(C.d_f)` (cell; `T'k = ((((block_of(C) == Bk) && (LO <= offset_of(C))) && (offset_of(C) < HI)) ? (Sk) : none)`).
   Accept exactly: one term per held group, **all of the method's groups for liveness, those of field f for a cell**, in the rows' order, `Gk`/`Sk`/`Bk`/`LO`/`HI` equal to the row's; `X` the same
   identifier in the `perm` and in every term. Rewrite the accepted sub-expression to its plain form (`perm(lvloc(block_of(X)).lv)`, `perm(C.v_f)`), so every later rule (the call-row rules, `PermCap`, the
   amount grammar) reads the text it read before. Anything near it that is not exactly that (a wrong share, a group the method does not hold, a term under another variable, a `+`, a duplicate,
   a dropped or reordered term, the else arm not `none`) is reported at its line.
2. `X`'s provenance is not checked (an own amount is `<=` the plain one: section 2.3 point 2); the lint checks the shape only.
3. The method's text with no such term is untouched.
4. Fixtures and mutants: beside `scripts/testdata/part_m_args/argv_loop.vpr`'s style, a fixture per form (cell with a literal, cell with a read-only global, range, `reads` char cell with cell terms, two
   groups) from `$S/668/e/{a1,a6,b3,b4,b7,g7}.vpr`, and `lint_mutate.py` classes for the refusals of point 1. The header paragraph (`lint_viper.py:86-91`) and the record's lint item say the amended rule.
   The 657 snapshot rule and its fixtures are not touched.

## 7. Tests to write (invariant 2: each rule one must-verify and one must-fail)

Names `tests/memory/lendgroup_*` (C and C++ both modes where the spelling is the same: `mode: c23, c++20`; the literal-to-`char*` rows C only, as `lit_equal3_owns_range_cap.c`). Pre-register each verdict from this
document; error lines are the test-mutator's to measure on the first run (invariant 1). "p/x" = my probe C file in `$S/668/p/` (copy the body; each is 10 lines).

Must-verify (Silicon on the hand-edited Viper agrees, 2.1):
`owns_cell_int_lit` (a1/D2), `owns_cell_ptr_lit` (D2 `clear`, `const char **`), `owns_cell_char_lit` (a5), `owns_cell_ro` (b3), `owns_range_lit` (a6), `owns_range_ro` (b4),
`reads_cell_char_lit` (b7), `reads_cell_int_ro` (b5), `owns_to_reads_cell_int_lit` (c2), `owns_to_reads_cell_char_lit` (c3), `owns_range_to_reads_range_lit` (c1), `owns_struct_lit` (c5),
`member_addr_lit` (g4), `two_cells_lit` (g6), `offset_range_lit` (g2), `rows_strcpy_param` (A2 `rows_fit`, `m[0]`), `strcpy_into_range_param` (g8), `callee_holds_literal` (g7, with a
bounded result so no overflow), loops (657's loop beside the lend): `loop_owns_cell_lit` (a8), `loop_owns_range_lit` (a7), `loop_reads_char_lit` (e1), `loop_reads_int_ro` (e2),
`loop_owns_cell_ro` (e3), `loop_owns_char_lit` (e4). **Real-alias positives:** `alias_literal_reads_char.c`: `main` passes a pointer into a literal (`const char *q = "abc"; f(q)`) to `f(const char *p)`
`reads(*p)`/`ensures reads(*p) && r == 97`, which reads its own literal `"abc"[1]` and lends `p` to `g` that also reads a literal and gives the share back (the literals may be one block); and
`alias_const_array_reads_range.c`: the same with a `static const int K[3]` and a `reads_range` of `int` passed through. Controls whose Viper must stay byte-for-byte (regenerate and diff): `reads_cell_int_lit` (b6), `reads_range_lit` (b8), `reads_range_ro` (b9),
`reads_range_char_lit` (c4), `local_cell_lit` (c6).

Must-fail twins (`memory/negative/`; each one cause, one line): `owns_cell_int_lit_keep.c` (d1: the callee keeps the cell, `permission` "returns without owning `*p`" at the return, as `d1n`), `owns_range_lit_keep.c` (d3),
`reads_to_owns_lit.c` (d2: the caller holds only `reads(*p)`, the callee needs `owns`: `permission` at the call), `owns_cell_lit_wrong.c` (a `check` after the call that does not follow from the callee's
`ensures`: `check`), `owns_range_lit_over.c` (the callee needs `owns_range(p, n + 1)`, the caller holds `n`: `permission` at the call), `rows_strcpy_over.c` (A2 `rows_over`: the user error at the
call, already in `rows.out`: 'permission ... needs to own the range'), a vacuity twin per positive family (`CERASTES_CHECK(false)` last), `reads_cell_char_lit_wrong.c` (a value check wrong after
`get`), a store through a `reads` place lent beside a literal: **do not write the keeping twin for `reads(*p)` of the group's field** (`d4_keep_reads_char_lit`): the user's `permission` AND an
internal check (exit 3, the same family as 657's second listed limit): hand-verified `e/d4.vpr.sil` shows 2 errors, one an unmapped "Postcondition of f_f__1 might not hold" in the aliased model; it fails closed
(exit 3) but a must-fail test cannot expect it. Pin it as a limit in the record instead. Real-alias twins: `alias_literal_keep.c` (as the positive but `g` keeps the cell through an `owns(*p)` of
`int`, must-fail at the return), `alias_literal_write.c` (`f` writes `*p` through a `reads` place which really is the literal: `permission`, "no group has `write`"), `alias_literal_callee_writes.c` (the callee writes
through a `reads(*p)` parameter: its own verification fails).

Self-test cases, a new `src/viper/selftest_cases74.inc` (`define_mc_cases()`, registered after `define_mb_cases()`/`selftest_cases73.inc` in `selftest.cpp` 1609-1610 and 2100; entry builders as 72's `Kit`),
names `mc_*`, `lcv` verifies, `lc` fails at the named row; each `has` the printed own-amount text and `lacks` it where it must not appear:
1. `mc_lend_owns_cell_lit` (D2) has `- ((lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)`; `mc_lend_owns_cell_ro` (inline, read-only global, one term `GB_K__0()`); `mc_lend_owns_range_lit`, `_ro`;
   `mc_lend_owns_cell_lit_two` (two terms, the order); `mc_lend_reads_char_lit` (cell terms with `offset_of(LIT_1()) + 4`); `mc_lend_reads_int_ro` (`GB_K__0()`, `0`, `2`); `mc_lend_owns_to_reads_lit` (liveness only: `lacks` the cell term);
2. `mc_lend_loop_owns_cell_lit` (a loop of 657 plus a lend in its body).
3. Must keep text (`lacks "? (write"` on the lend, `has` the plain line): `mc_lend_reads_range_lit` (caller `reads_range`), `mc_lend_reads_int_lit` (b6), `mc_lend_local_lit`, `mc_lend_heap_lit`, `mc_lend_ptr_local_lit` (a pointer local tied to a literal: root is the group; must keep text and verify), `mc_lend_assigned_formal_lit` (an assigned formal: `lacks`; exit 3 stays: so this one a rejection/limit case if the builder supports, else omitted).
4. Fails (`lc`): `mc_lend_cell_keep` (callee requires `owns`, no ensures: the postcondition row), `mc_lend_range_keep`, `mc_lend_reads_to_owns`, `mc_lend_cell_wrong` (a `check`), `mc_lend_vacuity` pairs.

## 8. Record text (amends record 0075 item 9, the paragraph "Amended in session 7")

Add after "Listed limits (fail closed; Audit L1):", replacing its second clause, in the record's style:

> **Amended in session 9 (question 668, the owner's answer): a parameter's place lent to a callee beside a held group.** A function that holds a group (a literal's or a read-only global's) and lends a place of its
> own parameter to a callee (`owns(*p)`, an `owns_range` or a `reads` cell of the group's field, a row `m[0]` into `strcpy`, an element `p + 1`, a member `&s->a`) ended in an internal check (exit 3, fail
> closed): the amount the call lends takes `perm(lvloc(block_of(p)).lv)` (and, for a `reads` cell, `perm(p.v_f)`, `perm(p.d_f)`), `perm` of a field sums every chunk whose receiver may be the same term (item 8: two
> literals may share storage, and nothing says a parameter's block is not a literal's or a read-only global's), and in the model where they are one block it already counts the group's share, which
> Silicon's exhale of the callee's precondition cannot draw (it consumes from the chunk whose receiver it can prove equal: the place's own). **Fix:** where the call's argument is, as written, an
> unassigned parameter's own place (the parameter's copy, or an element, row or member address over it), the amount takes the place's own amount: the same `perm(..)` less one term
> `((lvloc(block_of(p)) == lvloc(G)) ? S : none)` per held group of the function, in the order of the groups' rows, and for a `reads` cell of a held group's field the cell's value and flag amounts less
> `((block_of(p) == B && first <= offset_of(p) && offset_of(p) < first + count) ? S : none)` (the terms of the loop's snapshots). It applies to `owns` and `owns_range` sites, to a `reads` cell when a held group has the cell's field or the caller holds the
> parameter's place by `owns`, and to a `reads_range` site that has no read amount of the caller bounding it; elsewhere the text is as it was. **Sound:** a group's chunk contributes at most its share `S` to `perm`, so `perm` less the terms is
> at most what the non-group chunks hold in every model; the lent amount is a monotone function of it, so it is never more than it was (in a model where the blocks differ every term is `none` and the text is today's
> value), the callee gets back what it was lent, and a non-positive amount fails the call's own `none < amount` row (fail closed). A place that is not the parameter's own as written (a pointer local
> copy `r = p`, which cannot be told from a pointer local tied to a literal, whose `lvloc` is the group's; a place reached through a loaded or global pointer; an array part) keeps its text and its internal check. A callee that keeps the lent
> cell of a `reads` place of the group's field beside a literal is wrong and fails, and beside its own `permission` error also prints an internal check (exit 3: the aliased model's postcondition is unmapped), as the
> store limit below. No program of the suite has the new text (the regeneration is byte-identical). The lint (item 18's family, `lint_held_lends`) reads an accepted own amount in its plain form.

and strike from the earlier "Listed limits" the clause "a parameter's place lent to a callee beside a literal (...); both are owed to the session that next touches loop places": leave "a place reached through a loaded or global pointer ... still ends in the same internal check".

## 9. The orchestrator's item: `plain_b.c` and `plain_d.c` (`$S/test-mutator-663/rw/`)

**A different limit, not question 668's double count.** [R] `$S/668/p/plain_b.c`/`plain_d.c` copies run on the baseline: both exit 3,
"Silicon's own check of the precondition of `get` ... insufficient permission to access lvloc(block_of(t__0)).lv (program.vpr@103.3--103.75)" (plain_d: `@133.3--133.123`); `grep -c "LIT_\|GB_" plain_b.vpr plain_d.vpr`
is `0:0`: **there is no held group**. The call is `f_get__1(v_q__2, t__0, t__1, perm(lvloc(block_of(v_q__2)).lv) / 3, t__2)` (plain_b.vpr line 103) with `t__2 := perm(lvloc(block_of(t__0)).lv) / 3` (line 90): TWO places lent
in one call, the local cell `q` (a fresh `alloc_ptr_int()`) and the formal's range `a`; the only separation the lowering writes between them is the pairwise sum assert (lines 100-101,
`perm(lvloc(block_of(v_q__2)).lv) >= (perm(..)/3 + ((lvloc(block_of(v_q__2)) == lvloc(block_of(t__0))) ? t__2 : none))`), which is about the total; nothing says `block_of(v_q__2) != block_of(a)`. In the model where
they are one block each `perm` counts the other place's chunk, and the exhale again draws from one own chunk. It is the same *mechanism* (perm sums chunks of possibly-equal blocks; consumption is per chunk), the
other chunk being another place's, not a group's. The group fix does not touch it (no group; the subtracted terms would need the other place's amount as the term, a different design: either a fresh
local's block is made distinct from every parameter's (`alloc_ptr_*` ensures), or the pairwise rows subtract the other lend's own amount). **Only logged: pinned fail closed, home M8, not built here.** [I] a fix,
if wanted, is the allocation fact `block_of(v_q) != block_of(p)` for a local cell and every formal range, one `assume`-free statement of freshness in `alloc_ptr_*`'s contract.

## 10. Open points for the orchestrator

1. **Owner option** (prefer completeness): extend `formal_rooted` to a pointer local initialised from a formal and never assigned (`int *r = p; set(r);`, probe `c8`: the commonest remaining spelling). Cost: a lowering walk of the local's single initializer
   (the encoder's `StrRoot` chain machinery, `encode.cpp:22144`, is the model) and one more lint-visible form; not needed by D2, A2 or item 9's parenthesis.
2. The 668 question text said "beside a literal"; **read-only globals fail the same way** (b3, b4, b5, e2, e3) and are covered by the same fix.
3. `reads` cell of the group's field + a keeping callee: user error plus an internal check (exit 3); pinned as a limit in the record, no test.
4. The alternative that drops the predicates of 2.2(d) (always own-amount for a formal's lend beside a group) is simpler but changes the Viper of every `reads_range` lend of a formal beside a group, among them the
   suite's four 657 tests (8 files with the C++ mode): a stop rule for the owner. I do not recommend it.

## Evidence index

`$S/668/p/*.c|out|vpr` (frozen baseline runs), `$S/668/e/*.vpr` (hand edits; `edit.py`, `edit_reads.py` the transformers) and `e/*.vpr.sil` (Silicon): verified after the edit: `a1 a5 a6 a7 a8` (cells, range, loops; `a1_sub`),
`rows` (A2: the internal check of `rows_fit` gone; the two remaining errors are `rows_over` and `rows_memset_over`'s own), `b3 b4 b5 b7 c1 c2 c3 c5 e1 e2 e3 e4 g2 g4 g6 g8`, `g7` (only the probe's overflow rows),
`d1 d3` (one user-level error, as the no-literal twin), `d4` (two errors, 8). Baseline exit 3: every listed probe. Verifying on the baseline (must keep text): `b6 b8 b9 c4 c6`.

# part-q-encoder: the encoder half of question 597's lift (edg-backend, 2026-12-16)

Marks: [R] read in code or output of this session (file:line or command); [I] inferred. Base: `31ca9b27`, no `src/` edit. Probes: `build/m4.6/s3/edg-backend/probe/*.c` (30 files, written by `mkprobes.py`), run through the regeneration hook (no Silicon) with `runprobes.sh <cerastes> <outdir>` in both modes; today's outputs are `build/m4.6/s3/edg-backend/out-base/`. IL dumps: `build/m4.6/s3/edg-backend/p/qb.c23.il`, `qb.cpp20.il`.

## 0. The rule in one sentence

In the `ensures` clause of a **read `pure` function whose `requires` holds no instance** (not a getter), a `cerastes_forall(...)` call is accepted when it is **the whole operand of one `!`, and that `!` is the right operand of an `||` which is the whole clause or a top-level `&&` conjunct of it, and the `||`'s left operand holds no `cerastes_forall` call**. Nothing else changes: every other position, every other kind of function and every other clause keeps today's refusal and today's text. The encoder builds the same `Forall` node as for a positive quantifier, under a `Unary(Not)` that the existing `eok_not` code builds; it adds no VIR node kind and no field.

## 1. The exact IL shape [R: `qb.c23.il` 3388-3600, `qb.cpp20.il` 6225-6290]

`CERASTES_ENSURES(r, r || !cerastes_forall(byte_same, a, b, i, n))`, the attribute's one expression argument:

| Node | C23 | C++20 |
|---|---|---|
| root | `enk_operation eok_lor`, `type: int`, `operation.type_kind: tk_integer`, not compiler-generated | same, `type: bool` |
| `lor.operands` | first `enk_param_ref` (the binder `r`, param 1, type `bool`), its `next` is the `!` node | same |
| right operand | `eok_not`, `type: int`, `tk_integer`, `next: NULL` | `eok_not`, `type: bool` |
| `not.operands` | **the call node itself** (`eok_call`, `type: bool`, `eval_left_to_right`): no conversion between `!` and the call | same |

So no generated cast stands between `||` and `!` or between `!` and the call in either mode for this spelling (the `||` of C is `int`, its operand is `bool` already). The encoder peels generated casts anyway (`peel_generated_conversions`, encode.cpp:34622: a `compiler_generated` `eok_cast`/`eok_bool_cast` with one operand), as the existing positive rule does at every level, and **never** an explicit cast (`!(bool)cerastes_forall(...)`, probe p20, stays refused). Parentheses: `!(cerastes_forall(...))` is the same node (the `is_parenthesized` flag only), so it is accepted (probe p15); R1's parenthesis rule (`detect_logical_operand_parentheses`) did not fire on it or on any probe.

The VIR the unchanged encoder code then builds [I: from encode.cpp:27312 `eok_not`, 18182 `logical`, 14690 `logical_result`, 8903 `clause_bool`, 8825 `contract_truth`; I have not built it]: `Not(Forall)` as the right operand of `Binary(LOr, L, ...)`. In C the `!` is `BoolToInt(Not(Forall))`; `clause_bool` unwraps it to `Not(Forall)` because the operand is of type int, we are in a contract and `reads_heap` holds (a `Forall` whose body has an element read, which `q.read_classes > 0` guarantees: encode.cpp:22485), so `||`'s right operand is the bare `Not(Forall)` in both modes. The left operand may arrive as `ToBool(BoolToInt(..))` in C (a left operand that reads no memory is not unwrapped by `contract_truth`), as for today's accepted `!r || forall`. The clause root in C is `BoolToInt(LOr)` unwrapped by `clause_bool` for the same reason.

## 2. What the encoder accepts, in code (encode.cpp; ~40 lines)

1. A new set `std::set<an_expr_node_ptr> forall_negated_;` beside `forall_ok_` (21288): the calls in the new position. Not cleared, like `forall_ok_` (nodes are unique; the pure function's contract is encoded once, `encode_contract` has one caller, 8793).
2. `bool negated_forall_context() const`: **all** of `cx_.contract && cx_.annot == Annot::ensures && !cx_.annotation && !cx_.pure_body && !cx_.loop_clause && !cx_.check_clause && cx_.forall == nullptr && cx_.old_depth == 0 && !cx_.owning_count && cx_.routine != nullptr && cx_.pure_fn == cx_.routine && cx_.fn != nullptr && cx_.fn->pure && !cx_.fn->lemma && !cx_.fn->predicate && contract_instances_of(cx_.routine, Annot::requires_).empty()`. [R] `cx_.pure_fn = f->pure ? r : nullptr` is set per clause in `encode_contract` (9188), `f->pure` is `pure_reading_.count(r)` (8706); the pure function's **body** is read under `cx_.annot = requires_`, `cx_.pure_body = true` (11692-11702: excluded by the `annot` and `pure_body` terms); the `unfolding` scratch (13370-13384) is `requires_` too. A getter (an instance in `requires`) has its own `ensures` rule (9280: comparisons of the result and constants only) and keeps its refusal text (it is never marked).
3. `static an_expr_node_ptr negated_forall_call(an_expr_node_ptr n)`: `n = peel_generated_conversions(n)`; return null unless `n` is `eok_not` with exactly one operand `o`; `o = peel_generated_conversions(o)`; return `o` if it is a call kind whose `direct_callee` has `spec_fn == SpecFn::forall`, else null. (One `!`: `!!F` is refused, p08; `!(F && g)` is refused, p17.)
4. `mark_forall_positions(n, depth)` gets a third parameter `bool spine = false`: true only for the call at the contract site (9246) and passed on unchanged through `&&`; **false** through the right operand of `||`, an arm of `?:`, and at the loop (31943) and `check` (31849) sites (their `||` branch is the existing `forall_not_conjunct_` one, untouched). In the `||` branch for a contract (`cx_.contract`, after the existing `collect_forall_calls(ops[0U], forall_left_of_or_, 0)`):
   ```cpp
   if (spine && negated_forall_context())
   {
       std::set<an_expr_node_ptr> left;
       collect_forall_calls(ops[0U], left, 0);
       if (an_expr_node_ptr q {negated_forall_call(ops[1U])}; q != nullptr && left.empty())
       {
           forall_negated_.insert(q);
       }
   }
   ```
   then the existing `mark_forall_positions(ops[1U], depth + 1)` (a no-op for a `!` node, as today).
5. `forall_site_read`: the last test (22210) becomes `forall_ok_.count(e) == 0U && !(forall_negated_.count(e) != 0U && negated_forall_context())`: the context is re-tested at the use, so a marked node met in any other context is refused with the old text. The two refusals before it (`forall_not_conjunct_`, `forall_left_of_or_`) keep their order and their text; a node cannot be both marked negated and left-of-or (the marking runs only for the `||` that is the clause or a spine conjunct, whose left operand holds no quantifier, and the right operand of a spine `||` is in no left operand: p19 `(r || !F) || i == n` stays "on the left of `||`").
6. Nothing else: `forall_site_read` builds the same `Forall` (22485 `b_.forall(...)`), reads the same arguments with the same obligations (the trailing arguments are read outside the binder, `no_read`), and never looks at its parent. The `eok_not` case builds `Unary(Not, ...)`.

## 3. Where the same text stays refused (positive identification), with today's message [R: `out-base/`, all one error at the ENSURES/REQUIRES/CHECK line, identical in C23 and C++20]

Message G = "a quantifier in a position other than a conjunct, an operand of `||` or an arm of `?:` (under `!`, as an operand of `==` or of arithmetic, in a condition or in the guard of an atom: M4.8, question 249) (decision 0061 item 3)"; message L = "a quantifier on the left of `||` (write the plain condition first, ...: M4.8, question 249: positive positions only)"; message C = "a quantifier that is not a top-level `&&` conjunct of a loop invariant or a `check` (under `||` or in a `?:` arm: M4.8, question 262; ...)". **No message changes** (a new text only where the old would be wrong: G's "under `!`" is still true for every position that stays refused, including the accepted shape in the wrong kind of function, so I add none; the one existing pin of `!F`, `tests/memory/negative/forall_reject_not.c`, is `x && !F` in an ordinary `requires`: G, unchanged).

| Position (probe) | Today | After |
|---|---|---|
| `r \|\| !F` in the `ensures` of an **ordinary** function (o01), a **lemma**, a **predicate** | G | G (context test: `cx_.pure_fn` null) |
| in a `pure` function's **`requires`** (p14: `... && (n == 0 \|\| !F)`) | G | G (`annot != ensures`) |
| in a loop invariant (o03), a `check` (o04) | C | C (not a contract) |
| in a function's `decreases` / the pure **body** | refused (existing) | same (`annot`, `pure_body`) |
| `r == F` (p03), `r == !F` (p21), `(r \|\| !F) == true` (p22) | G | G (the clause root is `==`; the spine is not reached) |
| `!F` as a whole clause (p10), `!(r \|\| F)` (p11) | G | G (no `\|\|`; or `!` over `\|\|`) |
| `!F \|\| r` (p02), `F \|\| !F` (p16), `(r \|\| !F) \|\| i == n` (p19) | L | L (left of `\|\|`: marked first) |
| `r \|\| (!F && i < n)` (p07), `r \|\| !(F && i < n)` (p17), `r \|\| !!F` (p08), `r \|\| !(bool)F` (p20) | G | G (the right operand is not exactly `!` over a call) |
| `r \|\| (r \|\| !F)` written `i == n \|\| (r \|\| !F)` (p06) | G | G (nested `\|\|`: not on the spine; the old recursion marks nothing) |
| `i == n ? r : (r \|\| !F)` (p09), `i == n ? true : !F` (p12) | G | G (`?:` arm: spine false) |
| in a **getter's** `ensures` (a `pure` function whose `requires` holds an instance) | G | G (never marked; if it were it meets the getter rule at 9280) |
| `cerastes::forall` (C++ namespace spelling) | its own text (`forall_namespace`) | same |
| a quantifier whose function is refused (`read_forall_function`, argument mismatch, nested, ...) | its own text | same: the position test is before them, they run after it as today |

**Newly accepted** (every one reaches the VIR half; today refused with G; verdict after the joint build): p01 (the target: both `ensures`), p01b, p04 (`i <= n && (r || !F)`), p04b (`(r || !F) && i <= n`), p05 (`i == n || r || !F` = `(i == n || r) || !F`: right operand of the top `||`, left quantifier-free), p15 (`r || !(F)`), p18 (two such conjuncts), o06 (a `pure` function with only the new `ensures`), o07 (`r == 0 || !F`, a `size_t` result). The probes are the encoder's regression set: after the joint build I rerun them and diff against `out-base/`; the expected diff is exactly that list (accepted ones exit 3 at the hook if the VIR half accepts, or the VIR backstop's own text if not yet), all other probes byte-identical.

## 4. What the encoder hands the VIR (to agree with `part-q-vir.md`; not written yet when this was written, so these are my requirements on it)

- `Binary(LOr, L, Not(Forall))` as the clause or as a conjunct of the `LAnd` spine of a clause of a function with `Function::pure == true`, `Ctx::Ensures`. `Not` is `Unary(UnaryOp::Not, ...)` over a `bool`. `L` holds no `Forall` (checked by the encoder; `check.cpp`'s existing rule already refuses a `Forall` in the left operand, `mentions_forall`, check.cpp:4372-4380).
- **No new flag, node or field.** `check.cpp` must see the position from the tree: `forall_ok_` gets the `Forall` under `Not` under `LOr.b` only when (a) the clause's function is `pure`, (b) `ctx == Ensures`, (c) the `LOr` is the clause root or reached through `LAnd` only (peeling `ToBool(BoolToInt(x))` as `mark_forall_positions` does now, check.cpp:4390-4398), (d) `mentions_forall(LOr.a)` is false. Everywhere else the `Not` case in `expr` keeps refusing a `Forall` under it. I need `check.cpp` to carry the function's `pure` flag into the clause walk (`clause(c, ctx, what)` at 4242 has only `ctx`; the caller has the function).
- The encoder does not tell the VIR what the polarity means for the lowering: that is the il-analyst-q's (class rows, `__wf`, the short-circuit). If the il-analyst-q wants the encoder to restrict the left operand further (for example to the bare result `r`, the only left operand of the consumer), it is a one-line change in the marking (`left` must be `Result`): **I recommend NOT restricting**: the owner's answer says "right operand of `||`", the positive position `g || F` accepts any quantifier-free `g` today, and the guard machinery of the lowering is shared. I will restrict if the VIR design needs it; say so.

## 5. Soundness argument, encoder side

1. *A marked call is under the `!` we identified.* The call node has one parent in the IL; the marking inspects exactly `ops[1]` of the spine `||`, which is `!` over this call (after generated casts only). The encoder later meets the call as the operand of that `!` (the `eok_not` case reads `ops[0]` once) and the `Forall` becomes `Not`'s operand; no other path reaches the node (the `||` case reads both operands once, `logical`, 18182). If a rewrite ever moved the node, the use-time context test and `check.cpp`'s tree test (the backstop, which is positive identification on the VIR tree) refuse it.
2. *Context.* Marking and use both require the read-pure-function `ensures` context (item 2.2); a node in any other clause is never marked, and a marked node in another context is refused by the use-time test.
3. *Obligations.* The quantifier's arguments are read once outside the binder, as for a positive one; the body's obligations are the body's, read the same way. That they are asked in the same strength under `Not` is the il-analyst-q's argument (the lowering emits them); the encoder adds none and removes none.
4. *The `||` guard.* The encoder hands `Binary(LOr, L, R)`; whether `R`'s obligations are guarded by `!L` is the VIR's existing lowering of `LOr`, unchanged for the new `R`.
5. *The consumer.* The first `ensures` of the helper (`!r || F`) is accepted today and unchanged: the new code is reached only for a right operand `!F` (probe o05 control: still exit 3 at the hook).

## 6. Files I would change (after `GO-Q`)

- `src/backend/encode.cpp`: items 2.1-2.5, ~40 lines, plus the comment at 21310 and at 22200-22215 (the refusal text itself unchanged). `scripts/format.sh --check`.
- `include/cerastes.h` line 106, **in place, same line count** (so no declaration line in the header moves and the 11 rejection texts that quote its declaration lines, which this session's baseline already absorbed, keep their numbers): `...; `!cerastes_forall(...)` stands only as the right operand of `||` in the `ensures` of a `pure` function (record 0075 item 14).` Today's text "`!cerastes_forall(...)` stands nowhere" becomes wrong.
- `src/driver`: none. The build: the joint build with the il-analyst-q through the orchestrator (`flock build/m4.6/build.lock cmake --build build/cmake`).
- `internal/encoding.md` (the quantifiers' "Listed limits" paragraph, line 1239: "Left to M4.8: a quantifier under `!`, ..." gains "except the one position below"): add, after it:
  > **A negated quantifier in a read `pure` function's `ensures` (record 0075 item 14, question 597).** `mark_forall_positions` takes a `spine` flag (true at a contract clause's root, passed through `&&`, false everywhere below `||` and `?:`). On a spine `||` of a read `pure` function's `ensures` (`negated_forall_context`: `cx_.pure_fn` is the routine, `cx_.annot == Annot::ensures`, not the body, not a loop or a `check`, not a getter) whose left operand holds no `cerastes_forall` call and whose right operand is exactly one `!` over a `cerastes_forall` call (generated casts peeled, an explicit cast not), the call goes into `forall_negated_`, and `forall_site_read` accepts it if the context test still holds at the use. Nothing else changes: the clause is encoded by the ordinary `||` and `!` cases, so VIR holds `LOr(L, Not(Forall))`; `check.cpp` re-identifies the same one position from the tree. Every other position keeps message G, L or C.
- `internal/il-inventory.md` (quantifiers, near line 107): the shape of section 1 above (C23 `||`/`!` of type `int`, C++20 `bool`; the call is the `!`'s operand with no conversion; `||`'s operands chain through `next`; `--il_display` of the target clause, `qb.c23.il`).
- **Docs (not my files):** `doc/modules/ROOT/pages/annotations.adoc:1422` ("It may not stand under `!`, on the left of `||`, ...") and `verifying.adoc:1435` ("a quantifier inside another, under `!`, ...") each need "except as the right operand of `||` in a `pure` function's `ensures`" (invariant 8, and `include/cerastes.h:106` above). Tests for the doc owner / test-mutator: one must-verify and one must-fail per row of section 3's "newly accepted" list plus one pin per "stays refused" row that has no pin yet (only `forall_reject_not.c`, the `x && !F` requires, exists); the probe files are ready-made inputs.

## 7. Questions for the orchestrator

1. Left operand: any quantifier-free expression (my recommendation) or only the result `r`? (Section 4.)
2. The generic message G stays for the accepted shape in the wrong kind of function (no new text). A hint ("a negated quantifier as the right operand of `||` is read only in a `pure` function's `ensures`") would change only the texts of ordinary-function cases like probe o01 (no existing pin has the shape); I recommend against (narrowest).
3. The joint build: I implement after `GO-Q`, build under the flock with the il-analyst-q's edits in the tree, and rerun this probe set; the VIR backstop may refuse the new shape until its half is in.

# D3 design: `cerastes_old(a[k])` under a binder in a loop invariant (record 0065 item 14, narrowed; il-analyst instance 2)

Nothing here is built. Every line number is the worktree at HEAD 38c070b4 plus the uncommitted Part C tree.

## What is rejected today (ran)

`build/cerastes verify build/m4.5e2/s4/il/d3/inc_all.c --std=c23` and `--std=c++20`, exit 2, both modes the same
(out/inc_all.{c23,c++20}.out; `inc_all_twin.c` (requires `n >= 1`, first invariant `forall(added_one, a, i + 1)`) the same):

    inc_all.c", line 21: error #cerastes-old_outside_ensures: "cerastes::old" can only be used in "cerastes::ensures"
        CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(added_one, a, i))
    inc_all.c", line 22: error #cerastes-old_outside_ensures: ... CERASTES_INVARIANT(cerastes_forall(unchanged_from, a, n, i))

Line 21 and 22 are the two `CERASTES_INVARIANT` lines (the site of the `cerastes_forall`, not the `cerastes_old` on
the pure function's line 7 or 11: Encoder::report_position, src/backend/encode.cpp:4283-4285, moves every report made
inside a quantifier's body to `cx_.forall->site`). Two errors, one per invariant.

Which code (gdb on `build/cerastes verify ... --std=c++20`, break at cerastes::report_at; both modes are the same
path because `cerastes_old(e)` is the macro `*(__typeof__(e)*)cerastes_old_(&(e))` in both, include/cerastes.h:137):
`Encoder::indirect_read` (src/backend/encode.cpp:20241-20249) -> `reject(Diag::old_outside_ensures, e->position, "")`
at line 20246. The gate: `cx_.forall != nullptr` and the operand of the `*` is a cast of a call whose callee has
`spec_fn == SpecFn::old_c` (callee `cerastes_old_`, spec_fn at 14233). Its sibling for a `check` and for the `qf`
call form is encode.cpp:17757-17760 (`call`, a `cx_.forall != nullptr && qf != none` arm; the comment names
"M4.5e2 lifts it"). `old_c` itself (15330) also refuses `cx_.annot != Annot::ensures` (15335-15338).

Two further gates sit behind the encoder, found by reading (NOT run: nothing reaches them today):
- src/vir/check.cpp:4148-4152, `case Expr::Kind::Old`: `if (ctx != Ctx::Ensures) err("`old` outside an `ensures`")`.
  A loop invariant's ctx is `Ctx::Annot` with `in_invariant_` (check.cpp:4326, 4495).
- src/vir/lower.cpp:14195-14205, `case Expr::Kind::Old`: `if (cmode_ != CMode::None && reads_heap(*e.a)) { cold_ = true; lower(...) }`.
  In a loop invariant under a binder, `lower(*e.a)` reaches `deref` (7028) -> `fq_loop_read` (12208) because
  `fq_ != nullptr && cmode_ == CMode::Inv`; `fq_loop_read` never reads `cold_` (the old-state wrapper is
  `contract_read`'s `old_state {cold_ && (cmode_ == Method || cmode_ == Ret)}`, 12403, and `Inv` is neither). So if
  only the two gates above were lifted, the `Old` node would lower to the PLAIN current-state read:
  `a[k] == cerastes_old(a[k])` would become `a[k] == a[k]`, a tautology (`unchanged_from` would state nothing) and
  `added_one` would be false. Lifting the gates without the lowering is a soundness hole; the lowering is part of the change.
- `cerastes::old(a[k])` (the attribute namespace spelling, in a `.cpp`) never gets that far: it is refused at the front
  end, `error #cerastes-old_outside_ensures` at the `old` call inside the pure function's body (lines 9 and 13 of
  out/inc_all_ns.out), annotation_checks.cpp `check_old_in_spec_body` (658-682) / `body_on_constant` (2099). It stays so.
  The tutorial's form is the macro.

## The three pins (ran, both modes; out in pins/)

tests/memory/negative/old_loop_invariant_reject_{cell,elem,scalar}.c (all `rejected`, exit 2, two errors at L14):
cell `*p == cerastes_old(*p) + i`, elem `p[i] == cerastes_old(p[i])` (i the loop's local), scalar `n == cerastes_old(n)`.
Their diagnostics are `cerastes-unsupported_expression` ("a conversion to or from a pointer type", encode.cpp:17642,
`pointer_conversion`) and `cerastes-unsupported_type` (`const void *`, `value_type` 4655 via `reject_type` 4464): the
cast of `cerastes_old_`'s `const void *` result is encoded as an ordinary conversion, because OUTSIDE a quantifier
`indirect_read` has no old branch for a loop clause (it falls to `expr(ops[0U])` at ~20264; gdb frames: report_at <-
reject <- pointer_conversion <- conversion <- operation <- expr <- indirect_read). The gate at 20241 is under
`cx_.forall != nullptr`, so the change below does not touch these three: they stay rejected with the same two codes.
Only their `// Pins:` comments ("M4.5e2 lifts it") need re-pointing (to M8).

## The smallest change (soundness order: lowering, VIR check, encoder gate last)

Accept exactly: in the function of a `cerastes_forall` that sits in a loop INVARIANT (`cx_.loop_invariant && !cx_.check_clause`
and `cx_.forall != nullptr`), `cerastes_old(P[K])` where P is a pointer PARAMETER of the pure function (the slot of a
trailing pointer argument) and K is exactly the bound variable (the first parameter, slot 0), so the read is the
class `a[k]` of record 0061 item 7. Not `a[k + c]`, not `a[i]` with a trailing argument, not a pointer difference.
At the site the argument bound to P must be a `Local` that is a pointer PARAMETER variable of the verified function
which the function never assigns and never takes the address of; the function must have a `requires` range atom
over it (else the read has no place and the existing framing `permission` row reports it, fail closed).

1. src/vir/lower.cpp (VIR owner = il-analyst): `case Expr::Kind::Old` and `fq_loop_read`: when `fq_ != nullptr &&
   cmode_ == CMode::Inv`, lower the read as `fq_loop_read` does today, then wrap the READ'S VALUE in
   `low::old_(...)` (unlabeled, Viper's method-entry state; `low::old_` exists, lowered.cpp:132). S52 (d) wrote it as
   `old(<guarded read ternary>)`: `old(((block_of(loc(block_of(v_a), q0)) == block_of(p_a) && ...range...) ? loc(...).v_int : 0))`
   (tests/viper-smoke/memory/s52_d_inc_all.vpr:86 and 15 more lines). The read's own rows (permission, flag/initialized,
   bound), which `fq_loop_read` tags with the class and `forall_expr` quantifies, are rows of the CURRENT state: for an
   old read they must be rows about the entry state or be dropped in favour of the frame row; which of the two is the
   open point (below). Trial build needed: this is the one place the change is not predictable from reading.
2. src/vir/check.cpp (VIR owner): `case Expr::Kind::Old` (4148): accept `ctx == Ctx::Annot && in_invariant_ &&
   cur_forall_ != nullptr` in addition to `Ctx::Ensures`, only when `e.a` is `Deref(ElemAddr(ForallArg, Bound))`
   (the existing `cur_forall_` rule at 4170 already insists on a Deref), and, defence in depth, when the Forall's
   argument for that ForallArg is `Local` of `fn_->param_var(i)` for a parameter i with `assigned_params(*fn_)` not
   containing i and `address_taken == false` (`vir::assigned_params` is the helper encode.cpp:18031 uses; an
   assignment lives in the function BODY, which the encoder has not finished when it encodes the invariant, so
   the encoder cannot make this test: the VIR check is where it is made). Every other Old in an invariant keeps
   "`old` outside an `ensures`".
   WHY the unassigned/no-address condition: in the loop the invariant names the parameter by its LOCAL variable
   (`v_a__0`), not the formal (`p_a__0`); `old(loc(block_of(v_a__0), q0).v_int)` is the entry heap read at the
   CURRENT pointer. That is the entry value of a[k] only if `v_a__0` still holds the entry pointer. (An ensures names
   the immutable formal; this is why record 0061 item 12 lets `ensures` take an assigned parameter and the
   invariant not.)
3. src/backend/encode.cpp (edg-backend's file): `indirect_read` 20241-20249: when `cx_.loop_invariant &&
   !cx_.check_clause`, route to `old_c` (new entry: a restricted variant) instead of the unconditional reject; `old_c`'s
   `cx_.annot != Annot::ensures` test (15335) must admit this case. The restricted variant accepts exactly the shape
   above through the existing `elem_value_read`/`contract_element_address` (15385-15407 is the `old(p[i])` branch,
   `++cx_.old_depth` around the read, `b_.old(ev, l)`), and rejects every other operand with a NEW diagnostic text
   (below). `old_depth > 0` suppresses several offset forms (encode.cpp:2579) and refuses a nested quantifier
   (16498), as in an `ensures`; nothing else to change.

## Which `cerastes_old` forms stay rejected, with which message

- Not under a binder (the three pins, any other `cerastes_old` written directly in a loop invariant): unchanged, two
  diagnostics each (`unsupported_expression` + `unsupported_type`). They do not name M8. Naming M8 means a code or a
  text change that the `expect:` lines pin: see Question 1.
- Under a binder in a `check`: unchanged (`old_outside_ensures`, "can only be used in ensures"; the encode.cpp:17757
  and 20241 gates stay for `check_clause`).
- Under a binder in an invariant but not the shape: NEW `Diag::unsupported_annotation` at the site, text e.g.
  "`cerastes_old` in the function of a quantifier in a loop invariant other than the entry value of one element `a[k]` of a
  pointer parameter, k the bound variable (a by-value parameter, a cell `*p`, `a[k + c]`, a member, a struct element: M8,
  record 0065 item 14, question 260)". Covers: scalar `cerastes_old(n)`, `cerastes_old(*p)`, `a[k + 1]`, `a[i]` with `i` a
  trailing argument, a struct element, a member.
- The argument not an unassigned, address-free parameter (assigned `a`, `&a` taken, a local pointer, a stepped copy `q`):
  the VIR check message, e.g. "`old` in a loop invariant names a pointer the function assigns or takes the address
  of (M8, record 0065 item 12 and 14)". This is the item-12 case; its pin keeps its present behaviour in a function
  that has no loop invariant with this form.
- As a quantifier's ARGUMENT (`cerastes_forall(f, cerastes_old(a), ...)`): unchanged (encode.cpp:16684, M8, question 443 (b)).
- `cerastes_old(p)` (a pointer's own entry value), a by-value parameter, `cerastes_old(a[k])` in a `decreases`: unchanged
  (a measure with a quantifier is refused at `forall_site` anyway).

## Files that change

- src/backend/encode.cpp (edg-backend): the gate at 20241 and `old_c`'s annot test; the new message.
- src/vir/check.cpp (il-analyst): the Old case at 4148.
- src/vir/lower.cpp (il-analyst): the Old / fq_loop_read wrap.
- src/viper/selftest_cases*.inc (il-analyst): VIR self-test cases for the accepted shape (a quantified Old in an invariant) and for each
  VIR-level rejection; one must-fail twin per rule (invariant 2).
- tests/memory/: inc_all.c (verified), its off-by-one twin (error, requires n >= 1), and a pin per rejected shape above;
  the three `old_loop_invariant_reject_*.c` keep their `expect:` lines; their `// Pins:` comments are re-pointed.
- doc/: the tutorial's "An in-place loop" and the Memory page; error-messages.adoc for the new message.

## Regeneration

Expected differences against base1: none. The form was rejected, so no existing program's VIR or Viper reads
`Old` in an invariant. The lowering change is keyed on `fq_ != nullptr && cmode_ == Inv` and an Old node, which no
program has today.

## The obligation line for `old`'s framing (item 14: "OLDFRAME")

What S52 (d) found (record 0065 item 14 (d); tests/viper-smoke/memory/s52_d_inc_all.vpr, s52_d_oldframe_fail.vpr):
`inc_all` verifies with unlabeled `old(...)` in both invariants and WITHOUT the OLDFRAME line the as-built FRAME rows
(the loop's frame asserts of the same range) already stop an `old` read of an unowned slot first; the twin whose
second invariant names `n + 1` elements reports one error: the FRAME row when present, OLDFRAME alone when the FRAME
rows are left out, and with OLDFRAME dropped and FRAME present "the same one error".
What is NOT determined (no run says so): (a) a program with neither row (the lowering here may emit no FRAME row for an
`old` read, depending on point 1 above); Silicon's own behaviour for `old(x.f)` where the entry state holds no
permission to `x.f` was not isolated; (b) a loop whose frame at the head is smaller than the entry range (`free`
of the block, or a callee that gives away part of the range inside the loop), where the current-state FRAME row and
the entry-state read would disagree; for the narrowed form (`a` unassigned, no written atoms in invariants) the loop's
range IS the entry range, which is why S52 (d) found it redundant. Recommendation: build the OLDFRAME line (one
`inhale`-free invariant line, `old(range holds)`), since it costs one conjunct per old-class and removes dependence on
(a); decide by the soundness auditor, as the consumer audit says (notes/consumer-audit-2026-12-04.md, D3).

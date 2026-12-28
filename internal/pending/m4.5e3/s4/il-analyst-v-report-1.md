# il-analyst-v report 1 (M4.5e3 session 4, briefing 1: VIR shape and phase 1). Read only; no src/ edit, no build, no prover.

## Delivered
- `S/il-analyst-v/vir-shape.md` (VIR SHAPE READY, 13:52Z): no new node or field.  The array argument of a `Forall` or `Apply`
  is the address of the whole array, `ptr(Array(E,N))`: `GlobalAddr{g}` (F3), a pure `MemberAddr` chain (F2) over `Formal`,
  `GlobalAddr`, `AddrOf{struct local}` or `Local` pointer.  `N = arg->type.pointee->count`.  `bound_read` unchanged.
- `S/il-analyst-v/arg-table.md`: the checker's rules in order (accepts today / will accept / stays refused), item 10, the
  list for edg-backend, the `fqg_*` (about 20) and `fqa_*` (about 25) cases.

## Findings that others need
1. F2 `p->a` read by `->index` is a MEMBER number (a formal of that number would lend its ghost); `GlobalAddr::index` is 0.
   For il-analyst-l: `HvqKey::root` needs global ids numbered apart from formal numbers.
2. `marked_reads` tests the argument itself for a scalar read: F2 needs `member_chain_root(arg)` or a marked `p->a` passes it.
3. `p->a` uncollapsed and `&p->a[0]` are the same VIR nodes; only the encoder's collapse (on a decay alone) separates them.
4. `member_array`/global arguments are pointer-to-array values: check.cpp needs `array_addr_ok_` and `ok_members_` for them.
5. VIR has no `const`: only `Global::read_only` and `Var::frozen`.  A non-read-only `const` array is the encoder's alone.
6. Every new checker refusal needs an encoder refusal in front, or the user gets an internal error (list in arg-table.md).
7. Item 10: `vir.cpp` needs no change (`quantified_callee_offset` has no context, and today's code-mode named global array
   with a quantified callee must stay).  Refusal or build goes into `check.cpp`'s `apply`.  BUILD needs two extra tests there,
   because the substituted quantifier is not re-checked: the callee clause passes the formal bare (no `a + 1`), and it has no
   `*a`/`a[0]` read of it.  PIN is one line.

## Open, for the orchestrator (does not block phase 2 start)
- Item 10, build or pin: record says build if the fixtures show it.  My recommendation: build with the two tests if
  il-analyst-l's `apply_site_forall` and a T-S fixture carry it; else pin.  I need the answer before Commit 6's checker.
- Interpretations I will use unless told otherwise (each fails closed): `CERASTES_KEEPS` and do-once invariants refuse the new
  arguments (record names "a loop invariant and a `check`"); a `static` local structure counts as a named global in code; a
  by-value parameter's body copy counts as a structure local in code unless `const`; getters take none.

## Not done / not checked
- The shape for `s.a` (AddrOf of a struct local or by-value copy, `mark_address_taken` in encode.cpp) and the encoder's
  builds of `gs.a` as an application argument (front-end folded constant) are by reading, not probed.
- No counsel call used (0 of 3).

## Next (on your word)
Phase 2: Commit 5's checker (F3) then Commit 6's (F2), `selftest_cases113.inc`, its two lines in `selftest.cpp`.

# il-analyst-v2 report 2 (M4.5e3 s4): Commit 6's checker and cases (F2) are final

W = the worktree, S = W/build/m4.5e3/s4, X = S/f2-wt, M = S/il-analyst-v2.  Counsel calls: 0 of 3.  Nothing of mine edited in W since report 1.

## CHECKER F2 FINAL: self-test 6,048 lowering cases, 1,946 rejection cases, 0 problems (floors for check.sh; Commit 5's are 6,005 / 1,930)

## Changed in X (my four files; `selftest_cases109.inc` and `selftest.cpp` are Commit 5's, unchanged)
`src/vir/check.cpp`
- `array_argument` takes a bare array member of bools, integers, enumerations or pointers (`array_of_member`) on a root named one by one (`member_array_root`):
  in `requires`/`ensures` a pointer parameter to a structure, or a named global structure that is not `const` and no `static` local; in a loop invariant and a
  `check` (no `CERASTES_KEEPS`, no do-once invariant) a local structure that is not frozen, a pointer variable that is not address-taken, or a named global
  structure that is not `const`.  Global arrays stay F3's (contract only).
- `array_decay_of` admits the member's decay; `marked_reads` goes by the member chain's root; a bare member array that is not taken is refused by name in a
  quantifier; `apply`'s message names the member forms.  `vir.h`, `vir.cpp` unchanged.
- Item 10, one rule for globals and members (your ruling): the callee's clause is refused where it takes the parameter otherwise than bare, or reads it as `*a` or
  `a->m`; `a[0]`, `a[n - 1]` are accepted.  In a `check` every read at an index without the bound variable stays refused (see 1 below).
- `cerastes_old(a[k])` over a member argument in a loop invariant needed no new code (`old_in_invariant` refuses a non-parameter argument); it has a case.
`src/viper/selftest_cases113.inc`
- 41 `fqa_*` lowering cases, 17 `fqa_rej_*` refusals.
- Two cases of Commit 5 change with item 10: `fqg_rej_application_quantified_fixed` is gone (the form is accepted: `fqg_app_quantified_fixed` verifies,
  `_fail` gets `precondition`), and `_deref`'s pinned text is now "reads it with no index".  Neither exists at the baseline.

## Evidence
- Self-test (X's final build, l3's F2 lowering and edg-backend's F2 encoder in the tree): 6,048 / 1,946, 0 problems.  The Commit 5 build's output files (M/st2)
  and the 11,938 of S/base/st are byte-identical in X (checked on the run before the formatting of cases113, whose output is the same, M/x3 against it).
- Silicon: 41 of 41 `fqa_*` at their rows (M/sil3.log), after LOWERING F2 READY.  The `fqg_*` files are unchanged since Commit 5's run.  No must-fail verified.
- Planted: `fqa_app_quantified_no_fact_fail.vpr` with its clause row (line 124) replaced by `assert true` verifies (M/plant/).
- Format: clang-format on the four files in X clean.
- NOT run: `lint_viper.py` on the `fqa_*` files (lint-owner2's F2 rules are its own); `tests/` in X.

## Corrections of new cases after a first run (question 160)
- After the first self-test runs (no Silicon): atom numbering in `fqa_other_member_*`; the global structure's two initial leaves; the row's position in the past-bound
  and unwritten `check` cases (the quantifier, not the `check`); `fqa_two_structs_one_block_fail` has two rows at the return (`fail_only` 2, 1).
- After the first Silicon run (il-analyst-l3's): `fqa_global_struct_no_atom_fail` stated the clause over `gs.a` in the `ensures` too, a second `permission`; the
  `ensures` without the atom now states no clause.
- Drafts removed, not expressible: a range atom and a cell atom on one parameter are refused (record 0060 item 1), so mutator-ts's `x_p1a` (as written) and
  `x_range_d` cannot be built in VIR (`fqa_two_structs_one_block_fail` carries the `p[1]` shape as `q == p + 1`).  `x_c_mf`'s premise has no contract spelling.
  The other faults have their programs: x_formal, x_twostruct, x_celld, x_c_mm, x_noatom, x_appkeep, x_appqrow.

## For the orchestrator
1. An OLDER defect, fail closed, not fixed: a `pure` function whose quantified `requires` reads its pointer at an index without the bound variable (`a[0]`, `*a`),
   applied in a `check`, ends in exit 3 "a read the bound variable does not index in a quantifier of a `check` reached lowering".  A named local array; the
   frozen base binary (abeeeb3ef8) does it too: M/probes/chk0.cpp, chkd.cpp.  In an invariant it verifies.  Wants a row (a refusal by name in the encoder and in
   check.cpp, or the rows in the lowering).  For the new member arguments I refuse it, so F2 adds no way to it.
2. A test under `tests/` that pins item 10's refusal for `a[0]` / `a[n - 1]` at a global (Commit 5's rule) must flip to accepted with Commit 6; `*a`, `a->m` stay.
3. `S/il-analyst-v/arg-table.md`'s edg-backend list is current; edg-backend's ENCODER F2 READY already has item 10's changed rule.

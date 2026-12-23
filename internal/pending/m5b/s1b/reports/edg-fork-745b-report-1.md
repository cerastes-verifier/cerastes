# edg-fork-745b, report 1: the flag takes effect in C only

## Outcome

Built and committed on `m5b-745` (not pushed; `a12b846742` and `b75a94617a` not rewritten). Worktree clean, no process of mine running.

| SHA | Subject |
|---|---|
| `b3a94106bc` | `RAF_INCOMPLETE_PLACE_OPERANDS` takes effect in C only (code, docs, C++ tests turned into refusals, two new test attributes) |
| `736c7b1d3d` | Tests only: C refusals with the type completed, clang mode, new C cases |
| `0496dd9dfb` | One paragraph of `ext_intf.rst` |

cerastes side: nothing changes for it (set the flag on `kContract` as in report 2 of edg-fork-745). No IL layout change. The
text for upstream is rewritten: `$S/745/upstream-section.md` (5.17, U1 to U5).

## One point to decide or note

Under `--microsoft_bugs`, C++ now treats a flagged operand as an unflagged one, so a never-completed class passed to `...`
directly in a flagged attribute is **accepted** again (as on `7ca74c058a`; `b75a94617a` refused it) [R: probe]. C still refuses
it [R]. "Flag or not, today's behaviour" gives this; the audit's item 5 (refuse the mode in cerastes) covers it. cerastes's
handling of that mode: not run.

## Removed and kept

- Removed from `is_accepted_incomplete_place`: the template-declaration and instantiation depth tests, `is_template_class` and
  `is_nonreal_class`, `eok_ref_indirect` (C has no references), the `USE_CCTOR_TO_PASS_CLASS_TO_ELLIPSIS` `#if`. Added: `C_mode()`.
- Removed: the constant-folding skip in `conv_glvalue_to_prvalue`. C now takes the same path as for a complete type. The C
  comparisons stay SAME, also for `*(struct w *)&(int){0}` in GNU mode (not folded).
- Kept: `!expr_stack->suppress_diagnostics` (C sets it too [I]); the end-of-unit check, its per-unit variables, the PCH saved
  variables and the loop over secondary units in `fe_wrapup.c` (all needed by C). The "per-unit C++ wrap-up" has no code of
  its own: C++ reaches the check through `attribute_trans_unit_wrapup` with an empty list.

## Tests

- `GH-incomplete-place` (C++, 26 forms in clang and default mode, 52 cases): every accepted form of the old `-ok` file and the
  audit's `c2` (two cases), `c2x`, `d6`, `c3`, `c4`, `k1`, a list and a statement; each class completed later; one error each, at
  the operand. `GH-incomplete-place-ok` and its recordings are deleted.
- `GH-incomplete-place-c` (23 cases in clang and default mode plus the `overloadable` one, 47): `struct w` completed wherever it
  was not; new: list (`r_place_list`, `(X+)` on `r|s:+i!`), `r_place_first`, a tag of a nested block of the body.
- `GH-incomplete-place-c-ok`: list on a routine and a loop, `r_place_first`, the tag completed in the body of the definition
  (both forms), the empty structure, `overloadable` with the ellipsis chosen.

## Proofs [R]

- HEAD: the three files, 102 cases pass (`cpfe`; C++ also `cpfe-cp`), recordings equal. The first commit alone also passes its
  tests with no recording difference.
- On `b75a94617a`: C++ 52 of 52 fail (accepted there; the two list cases fail because `r_place_list` does not exist there).
  `-c-ok` 3 of 3 fail (the new attributes). `-c` 10 of 47 fail, only the list and first cases (attributes unknown there): **the
  other 37 record what holds** (C behaviour is not changed by these commits).
- On `7ca74c058a` (built from `git archive`, `$S/745/parent-stock`): C++ 52/52 fail, `-c-ok` 3/3, `-c` 43 of 47 (the four that
  pass: unflagged attribute, outside an attribute).
- Other `GH-*` tests that name `r_` attributes (141 files, 1096 cases; 866 C++ cases also with `cpfe-cp`): output identical on
  HEAD and `7ca74c058a` except `time_of_compilation`. Both fail `GH-spec-only-empty-decl-c` (rc 4) under this local tool.
- `$S/745/ilcmp-c.py` (output `ilcmp-c.out`): 12 C pairs SAME, negative control DIFF. (`ilcmp.py` itself stops on C++ now.)
- The audit's probes: 74 C runs identical to `b75a94617a`; 90 C++ runs give the same errors with the flagged attributes as with
  `r_pre`/`r_tpre`/`r_post`; its C++ mismatch probes now error at the operand.
- C, two units and a precompiled header (probes; `setarch -R` for the PCH to load): a never-completed operand is refused.

## Not tested

No test file for two units or a PCH: a `.sft` test compiles one file once; it needs a `.mft` directory or a `//script:` run by
EDG's harness, which is not on this workstation. EDG's docker harness and suites; modules; a cerastes build or run; no mutation
run to show that the completed `-c` cases catch a leaked flag (by construction [I]).

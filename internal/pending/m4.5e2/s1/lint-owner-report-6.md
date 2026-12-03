# lint-owner report 6 (M4.5e2 session 1: Flips P's 18 more map lines, and Part B's lint on refs/tmp/e2-jb1), 2026-12-02

## 1. Flips P's testdata edits, completed
Applied the 18 verified matches in `part_d` and `part_e` (ran `fp1_maps.py ... --apply` in lane lint against the fp1 regen maps; message text only; each matched on (file, line, column, message-with-the-clause-removed) with a unique emitted text):
`part_d/emitted_owner_beside.vpr.map` 10 lines, `part_d/emitted_owner_member.vpr.map` 6, `part_e/real_matrix_member_nested.vpr.map` 2. Checked on the diff: 18 old lines, 18 new lines, every new line equals its old line plus the clause
(", or `X` may be one past the end of its object"); the three files were copied back to the Mac worktree. **Flips P's testdata change set is now 21 lines in 6 files**: lint_step `real_garr_calls` 1, part_a `real_c_ptr_arith_sub` 1 and `e2a_a3_add_sub_walk` 1, and these 18.
**Stale provenance, named (not edited; no source to verify):** the old-form `permission` lines whose sources are not in the repo, 253 in `part_d` and `part_e` (t.c, `build/e1e2c-tm9/...`, `build/tm11s4/...` and similar), and 39 in `lint_step` (those are named-root or element places that take no clause by the rule
and so are already emitted text, see report 5), plus the `part_w` maps (not searched this time: report 5's dry run over all of `scripts/testdata` gave unmatched 364 in total). No lint rule reads any of them.

## 2. Part B's lint (refs/tmp/e2-jb1 = f91ade1045)
Copy (`cp -a` of lane edg's `e2-jb1-regen` and `e2-jb1-vir` into lane lint `build/e2-jb1/`, 338 MB; "JB1 COPIED" in the state file) and refs/tmp/e2-lint07 (= e2-jb1 + my testdata and test file; 21 lines in 6 files differ) shipped, `git status --short` empty.
`lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 = the frozen base lint. Ran, 6 jobs:
| check | result |
|---|---|
| lintcmp frozen base vs lane lint, `e2-jb1-regen` (7,746 files) | 0 problem lines in base and new; 0 newly refused; 0 newly clean |
| same, `e2-jb1-vir` (3,725 cases, 27 new `e2b_*`) | 0 / 0; 0 newly refused; 0 newly clean |
| total | 11,471 files; nothing newly refused |
| plain `lint_viper.py` over the regeneration (MANIFEST tie) | "2 problems in 7746 files": both are the MANIFEST naming `tests/memory/negative/ptr_step_owning_member.c.{c23,c++20}.vpr`, "listed but not there (fewer files than the 7748 the run expects)": the test defect you named, not a finding on any file's text |
| plain `lint_viper.py` over `e2-jb1-vir/*.vpr` | "3725 files clean" |
| `test_lint_viper.py` at e2-lint07 | 1,490 tests OK (144.8 s) |
**Part B shapes the lint refuses: none** (0 problem lines over 11,471 files). Read of the real text (e.g. `ptr_step_param.c`, the walks): the update is an ordinary assignment `v_q__1 := loc(block_of(v_q__1), offset_of(v_q__1) + 1)` of a pointer local, or `... - 1` for
`p--`, with the rows of Part A's item 2 before it; the lint reads no rule over an assignment to a pointer local (its flag, jump and ghost-amount rules read `d_`, `held_`, `Perm` locals and cells). So Part B adds no
admission beyond Part A's: **a missing row (the bound/null/lifetime rows of the stepped value, the owner value row of a stepped owning pointer, a `uninit_ref_initialized` row) is not noticed by the lint**, as
for Part A (pinned for Part A's rows by `test_listed_admission_*`; I did not add a Part B pin: the rows of `p++` are Part A's `p + 1` rows). The negatives (`ptr_step_owning_member`'s test defect aside) are guarded by the harness.
No rule written, none needed; no amount, guard, kept-flag or offset-zero rule touched.

## 3. State
Worktree (Mac) changes of mine: `scripts/test_lint_viper.py` (class PartAPointerArithmeticTests), untracked `scripts/testdata/part_a/` (18 files), and the six edited maps above. Nothing committed by me.
Pending, optional: the `p - q`/step body-row rule (report 2 section 3: a missing-row guard), a Part B pin, the `part_w` maps' search; the e2-jb1 copy is in lane lint `build/e2-jb1` (338 MB).

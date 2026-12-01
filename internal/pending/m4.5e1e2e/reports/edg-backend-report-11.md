# edg-backend report 11: the third joined proof, j3 (lane `edg`)

2026-12-01. Nothing committed, no worktree file edited. Lane `work` and lane `il` untouched; lane `edg`'s other build/ subdirectories (build/audit-A3/ and the rest) untouched.

## Result in one paragraph
No unexpected difference. Neutrality holds against the baseline and against j2's regeneration (0 differences each); the VIR self-test is 3,618 / 584 / 0 problems with every baseline file and every j2 file byte-identical; the rejections differ from j2's record only by the whole-values pin's six rows and the staging pin's flip to `<verified>`; the lint is clean (0 and 0); `format.sh --check` says "95 files conform" (95, not 94).

## Step 1: gates
`git diff --stat refs/tmp/e1e2e-j3 refs/tmp/e1e2e-edg4 -- src/backend`: empty. `git diff --stat refs/tmp/e1e2e-j3 refs/tmp/e1e2e-il121 -- src/vir src/viper`: empty. j3 = 6b9de2d910c3f7282d373c6bd4baaa3d38b866b7. The lane's encoder has `kOpenDepth3Local {true}`, `kOpenDepth3RowParam {true}`, `kOpenDepth3StructRange {false}`, `kOpenDepth3Static {false}`, `kOpenDepth3Member {false}`, `kOpenDepth3Literal {false}`.

## Step 2: ship and build (lane `edg`)
`box_lane.sh ship edg refs/tmp/e1e2e-j3`: HEAD 6b9de2d910, `git status --short` empty; `box_lane.sh build edg` rc 0, 54 s.

## Step 3: neutrality
- `regen_vpr.py --out build/e1e2e-j3/regen -j 32`: **7,577 expected, 7,577 written, 0 missing** (26 s).
- `vprdiff.py` against the baseline: **7,439 identical, 0 differences**; 138 entries only in new (69 programs x 2 modes).
- `vprdiff.py` against j2's regeneration (copied host-side from lane `work` into this lane's build/e1e2e-j2/): 7,511 in both, **7,511 identical, 0 differences**; 66 entries only in new = **33 new programs** (x 2 modes). The five test files named for explanation (`matrix_depth3_member_sequencing`, `_sequencing_unsequenced`, `_cells_wrong`, `_loop_index_high`, `_loop_invariant_entry`) are not differences: they do not exist in j2's tree (all 34 files of `tests/` between j2 and j3 are new: `git diff --stat j2 j3 -- tests` = 34 files, 1,077 insertions, 0 deletions), so they appear among the new programs (one of the 34 new files, `matrix_depth3_member_whole_values_reject.c`, is a rejection and has no Viper: 34 - 1 = 33).

## Step 4: VIR self-test
`cerastes-vir-selftest build/e1e2e-j3/vir`: rc 0, **3,618 lowering cases, 584 rejection cases, 0 problems**. Files: baseline 6,702, j2 6,996, j3 7,236 (= 3,618 x 2). Only in baseline: 0; differing among the baseline's: **0**; only in j2: 0; differing among j2's: **0**.

## Step 5: rejections
`rejections.py ... --base build/e1e2e-j1/rejected-base.txt` (= the s0 base): 2,713 runs, 4,071 lines (j2: 2,711 / 4,061). Against j2's record (`build/e1e2e-j2/rej.txt`), the differences are exactly:
- added `tests/memory/negative/matrix_depth3_member_whole_values_reject.c` (both modes): `unsupported_type` at L28, 37, 45, 53, 60, 67 (the six whole-value rows, as its header);
- `tests/memory/negative/matrix_reject_slice4_staging.c` (both modes): its two `unsupported_expression` rows at L25 are gone and the run gives `<verified>` (line 0); this is the tool's only MISMATCH with a header ("expected a rejection, but the program verified (exit status 0)"), the pin to be retired.
Nothing else.

## Step 6: lint (the lane's own tree, scripts/lint_viper.py of j3 = tm-l3a's)
- over `build/e1e2e-j3/regen` (directory form): **"lint_viper: 7577 files clean"**, rc 0;
- over `build/e1e2e-j3/vir/*.vpr` (glob form): **"lint_viper: 3618 files clean"**, rc 0.
Problem lines **0 and 0**: slice 2's self-test cases meet their lint rules in the joined tree, as do the two-matrix cases.

## Step 7: format
`scripts/format.sh --check`: **"95 files conform"** (the expected 94 plus one: a file added in the tree since the earlier count, likely `src/viper/selftest_cases38.inc` and its siblings; I did not identify which).

## Step 8: VIR_CASES_MIN
Not changed in the worktree (scripts/check.sh still 3351 there). **It must become 3618.**

## Lane `edg` at the end
HEAD 6b9de2d910 (refs/tmp/e1e2e-j3), `git status --short` empty, built, nothing running, as asked, for the test-mutator. Extra ignored files in its build/: e1e2e-j3/ (regen, vir, logs, lists, lint outputs), e1e2e-j2/ and e1e2e-j1/ (the copies the comparisons used), e1e2e-j3run.sh and e1e2e-j3run.out.

## What did not run
`run_tests.py`, `check.sh`, any Silicon run of the new programs (regen writes Viper only), and an identification of the 95th file in the format count.

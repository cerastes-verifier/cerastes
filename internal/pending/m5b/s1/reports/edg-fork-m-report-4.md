# edg-fork-m-2, report 4 (2026-12-23 07:05Z): run T, the two fix-up commits, the `changes` run at the tip

## Outcome
**Final tip: `7ca74c058abc301175f15b0fbf4517d09eea2a79` on `m5b-asm`** (`81af5f444b` + 16 commits: the lanes' 14, then
`c915b633c1` and `7ca74c058a`). The `changes` run at it has **no difference from its expectations in either
configuration**. `cerastes-m5b` is still at `81af5f444b`. Nothing of mine is running, on the box or here.

## Run T (e5e358c3a9; 06:44Z to 06:57Z, 24 jobs, edgy exit 0)
| Suite | x64 non-PASS (diff) | x64_cp non-PASS (diff) |
|---|---|---|
| changes | 86 (0) | 293 (7) |
| regressions | 10 (0) | 21 (0) |
| imported | 9057 (3) | 9042 (3) |
| edg | 84 (1) | 266 (1) |
| cwg | 150 (2) | 150 (1) |
| stdlib | 3 (0) | 3 (0) |

`cmp_run.py` = `edgy`'s own +/- lines: 6 and 12 (18 `+` lines) [R]. x64: run U's six only. x64_cp: run U's five, the
five GH-generic-lambda-substitution cases of run M, and two new: GH-first-decl-ok 4, GH-first-decl-clang-ok 4.

## The five generic-lambda cases: upstream `cb9b7b6ac5`
"Add macro configurations that vary options CI never builds [GH #348]" also adds `ALL_TEMPLATE_INFO_IN_IL=1` and
`PARENS_IN_IL=1` to `cmake/macro-conf/default/cpfe-cp.cmakedef`: the back end writes templates from the IL. Bisected on
upstream alone over `7d987c9fcd..5f9fcbce53` (50 commits); all five cases write `{ }` for the lambda's body at its
parent `c7ca1803e3` and the body at it [R]. Commit **`c915b633c1`**: the five `FAIL` lines out of the `_cp` log, the
five `edg_x86_64_cp.N.1.txt` recordings removed; each observed output (0 bytes) equals `default.N.1.txt` (header
only); cases 3, 5, 7, 9 untouched.

## The two new cases: an old fork defect, recorded
`gen_attributes_full` (cp_gen_be.c) skips a registered attribute before writing the group's end, so a `[[...]]` group
that ends in one stays open: `[[maybe_unused, edg::r_pre(true)]] void a();` -> `[[maybe_unusedvoid a();`;
`[[using edg: r_first]] void uu();` (the tests' case) -> `[[using edg:void uu();`. Since `ae98d79a22`; `c7c4769bca`
does the same, upstream does not [R]. Only `cpfe-cp`. Reproducer: `$S/m/bug-cpgen-group/`.
Commit **`7ca74c058a`**: two `FAIL` lines and four recording files (`edgy -W` on the box, those two tests only; edgy's
re-sorting of the log not taken), and the 10 over-long lines of this session wrapped (no token or word changed; built,
0 warnings). Session 2's fix turns the two lines into passes.

## Outputs: run U against run T, every case of every test run U executed, not only the failing ones
47,648 cases (x64) and 47,574 (x64_cp): status and output files equal except three upstream tests, the same in both
(box: `~/cerastes-m5b/edg-suites/runs/T/cmp-outputs.txt`, script `boxcmp.py`) [R]:
- `imported/gnu/cpp/cpp2a/lambda-targ4`, `lambda-uneval7`: `FAIL` -> `PASS`, which the fork's `imported.log` records;
- `imported/clang/cpp/SemaCXX/lambda-unevaluated` cases 1, 2 (status `PASS` both): line 67 no longer says `N` is
  undefined, line 68 reports an ambiguity. `c7c4769bca` already gave that [R, locally].
All three are the fork's `c539de4101`, from before this session ([R] for the third; [I] for the two others' cause).
Run U's six differing-from-expectation tests have equal output in U and T.
**Run M against run T** (today's 14 commits): no difference in any non-GH test; among the tests both ran, only
GH-postfunc-subst-error 10, 11, 14 (now `PASS`).

## GH cases that ran (run T, and the same counts at the tip)
| | edg_x86_64 | edg_x86_64_cp |
|---|---|---|
| all `GH-*`: tests / cases | 166 / 1155 | 140 / 966 |
| `GH-first-decl*` | 17 / 174 | 15 / 134 |
| `GH-decl-list-attrs*` | 4 / 26 | 4 / 26 |
| `GH-postfunc-requires-lambda*` | 2 / 23 | 0 (requirements not met) |
| `GH-postfunc-subst-error*` | 5 / 78 | 0 (requirements not met) |
At the tip: x64 all 1155 `PASS`; x64_cp 964 `PASS` and the 2 recorded `FAIL`.

**Recordings and `_cp` lines the harness asked for:** only the two above. Lane R's three lambda `-ok` tests need no
recording (no `match_regex`, no output; `PASS` without one, and their `_cp` lines are there).

## The `changes` run at the tip (7ca74c058a; ended 07:03Z, 24 jobs, edgy exit 0)
1617 tests per configuration. x64: 86 non-PASS, 0 differences. x64_cp: 288, 0 differences; no `+`/`-` line [R].
Against run T's outputs: only the two recorded cases and the five generic-lambda cases changed status (mismatch gone).
The other five suites ran at `e5e358c3a9`; the two commits since change no compiled token.

## Not run
32-bit configurations, the cerastes configuration build, EDG's harness for anything but the above.

## Left
`$S/m/base-src` and my bisect worktree are removed. Box: `~/cerastes-m5b/edg-suites` (tree with branch `m5b-asm` at the
tip, runs U, M, T, W, T2) kept; no container of mine, 0 zombies. `$S/merge-resolutions.md` section 3 has both fix-ups.

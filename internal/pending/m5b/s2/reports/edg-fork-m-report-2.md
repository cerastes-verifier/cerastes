# edg-fork-m, report 2 (2026-12-23 19:17Z): the trial assembly (A to D)

## Outcome
- **`m5b-asm` = `edb71fd4c7ec48081214758ad5547133a3c6e991`** (worktree `.claude/worktrees/m5b-asm`, clean). Builds; 0
  `warning:` lines at every step [R]. `cerastes` and `cerastes-m5b` are still at `088182e8b1` [R: rev-parse cerastes].
- **`cerastes-1021-fntype` = `3a7d6444bb8ba58c82151990d2a7c68d0ef3a85b`** (parents `23c58997bf`, `4af5462523`; no
  conflict). Its temporary worktree is removed.
- Every change of a `GH-*` result or output against `m/base-bin` belongs to a new or modified test of the named
  commits; the forced verifier's mode has no finding [R].
- **Two things to act on:** (1) one new test will make run T2 differ on `edg_x86_64_cp`; (2) I resolved one conflict
  myself (`error_msg.txt`).

## 1. The test that needs a fix (lane A)
`GH-pp-events-attributes-scan.sft.cpp` fails under `cpfe-cp`: `Command-line error: invalid option:
--no_defer_parse_function_templates` [R]. It lacks `//require:FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED 1`,
which `GH-first-decl-clang-nodefer` (same option) has. Lane A's report 2 names the limit; without the line the harness
runs the test in `_cp` [I]. Fix: add the line **and mind the line numbers**: its `match_regex` names source lines
(`at line 17 column 1`, ...), so replace a comment line or regenerate the expectation. Its `_cp` line
(`REQUIREMENTS NOT MET`) then comes with the recordings at item 3. It passes under `cpfe` [R].

## 2. The conflict (step 5)
Cherry-picking or merging `b4a40ed591` onto `d7063750b4` conflicts in `src/error_msg.txt`: A and I each append a
message at the end. Resolved: both, A's first. The merged tree equals the tree of `git merge-tree` for the cherry-pick
except the three marker lines [R: logs/5.pick-tree.txt]. It is the only conflict.

## Numbers of the new messages [R: err_codes.h]
At the tip: `ec_spec_only_not_alone` **3656**, `ec_pp_value_wraps` **3657**. At `4af5462523` (cerastes's next pin):
`ec_pp_value_wraps` **3634**. The new tests name the diagnostic (`--diag_error=pp_value_wraps`); no expectation
prints either number.

## A: the steps (lane commit -> on m5b-asm), each tested with the parent's binaries and its own, cpfe and cpfe-cp
| step | commit | on the tip | on the parent / on itself |
|---|---|---|---|
| 1 | P `c759f65083` | `4d8328bfd1` | 11 fail / all pass |
| 2 | A `4ba2fda06e` | `3cc9c9c876` | 41 fail (`-ok` pass) / all pass |
| 3 | A `33a35afff8` | `1a0ef60d90` | 4 fail (`-ok` passes) / all pass but `-scan` under cpfe-cp (item 1) |
| 4 | A `d6434cd7b6` | `d7063750b4` | tests only: pass / pass |
| 5 | merge `cerastes-1021` | `cc2d61e458` | 25 fail (`-off` 1, 2 pass) / all pass |
| 6 | I `3243a81f78` | `5c74f142cd` | 6 fail / pass |
| 7 | I `a7de8f7204` | `6843491205` | 9 fail / pass (`-c`, `-ok` pass on both) |
| 8 | I `8dbbb42dd0` | `250fb5d9c4` | 6 fail / pass |
| 9 | I `c748192499` | `9d5ba17d6e` | by hand (rp): parent's generated C++ has 12 compile errors; own compiles, runs, rc 0 |
| 10 | I `2efb6202e3` | `faa96eaa7d` | tests only: pass / pass |
| 11 | I `21b8c63751` | `eeb822d0e7` | no test (assert and a moved macro) |
| 12 | merge `cerastes-1021-fntype` | `edb71fd4c7` | tree equal to its first parent's (`d36e15d612c4`) [R] |
`aa33036529` skipped: same `git patch-id --stable` as `c759f65083` [R]. Ancestors of the tip [R]: `088182e8b1`,
`76cfd06573`, `23c58997bf`, `4af5462523`, `3a7d6444bb`. No trailer, no `cerastes` in an added line, `il_def.h`
untouched [R].

## B: the twin
`git diff --numstat 23c58997bf 3a7d6444bb` = that of the pin's commit; its tree = `merge-tree`'s cherry-pick of
`b4a40ed591` onto `23c58997bf` [R]. All 153 `GH-*` files, twin against `23c58997bf` (both built here), 933 cases,
cpfe and cpfe-cp: only the 9 `GH-pp-wrap*` files differ (25 cases, now all pass). Under cpfe the one failing file at
the twin is `GH-spec-only-empty-decl-c` (the runner does not read `;fp`/`;fn`).

## C: the tip
- All 214 `GH-*` files, `m/base-bin` against the tip (both with the tip's tests), 1464 cases [R: m/cmp-tip.txt]:
  26 tests differ under cpfe, 25 under cpfe-cp, all new tests. 8 new or modified tests give equal output on both
  (the `-ok` and `-c` ones, `GH-incomplete-place-c-ok`, `GH-registered-attr-group` which this runner only parses).
- Under cpfe at the tip: only `GH-spec-only-empty-decl-c`. Under cpfe-cp: 188 failing cases, all but 4 with a line in
  `edg_x86_64_cp/changes.log`; the 4 are `-scan` (item 1) and `-empty-decl-c`'s three.
- **Forced mode** (`--clang_version=210108`, C++ also `--no_defer_parse_function_templates --instantiate=used`), 34
  new or modified files [R: m/forced-tip.txt, script m/forced.py]: 80 `fn` and 34 `fp` runs, each also as written:
  0 accepted `fn`, 0 refused `fp`, 0 `match_regex` misses. Skipped: 5 Microsoft-mode cases, the `rp` test.
- Seen, not investigated: `GH-spec-only-interp-ok` (a new `-ok` test) passes on both, and the tip adds
  `warning: variable "w" was set but never used` at line 21.

## D and what run T2 will need
The tip is on the old computer: `tree`'s branch `m5b-asm` = `edb71fd4c7` (from `m5b-asm.bundle`). **No run started.**
- **No new test has a recording** (`.rto`) or a `_cp` line: 33 added files, most with `match_regex` [R]. Expect run
  T2 to show them; item 3's `-W` commit makes them.

## Not run
Run T2, EDG's harness, the cerastes configuration build, 32-bit. The twin was not run under the forced mode.

## Left
Nothing of mine is running. Kept: worktree `m5b-asm`, builds `m/asm/stock`, `m/fntype`, branches `m5b-asm`,
`cerastes-1021-fntype`. Logs `m/asm/logs/`.

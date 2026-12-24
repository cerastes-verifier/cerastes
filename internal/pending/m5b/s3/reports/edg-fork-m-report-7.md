# edg-fork-m-3, report 7 (2026-12-24 06:32Z): the last assembly, Run T5, the last recordings

## Outcome
**Final tip: `cerastes-m5b` = `9a224d16f21c42126b4be066e73e7b2db9c1780e`** (worktree `.claude/worktrees/m5b-fork` clean, not pushed,
27 commits over `707518db46`). `changes` at this tip differs from the expectations in **0** entries in both 64-bit
configurations. Open: nothing that needs a commit. Cleanup (item 5) **not done**: waits for your word.

## Commits on `3518413b56` [R]
| hash | subject (short) |
|---|---|
| `e6375a92d3` `6c03b9c99f` `1f56c0e508` `db189714a1` | the picks of `66716eed88` `6a5b659f4f` `9b12fd6a67` `088471cc57` (`range-diff`: all `=`) |
| `0d9c8687ea` | case 4 of `GH-spec-only-using-friend-ok` in its own file `...-ok-value.sft.cpp`, `//require:DO_IL_LOWERING 1` (the other case 5 is now 4, `//cases:4`) |
| `e5ec37889c` | the three text changes of the second re-read, `doc/source/ext_intf.rst` only |
| `9a224d16f2` | recordings of the 7 new files (52 files) and one line in `edg_x86_64_cp/changes.log` |

## The picks [R: `m/pick-<commit>.txt`]
0 build warnings each. Refusal files fail on the parent and pass on themselves (`cpfe`, `cpfe-cp`): using-friend 7 of 8
cases fail on the parent (and 4 of 5 of its `-ok`), friend 5 of 5, generic-lambda 6 of 6. `088471cc57` has no test (text).
`0d9c8687ea` (test layout): both files pass on the tip, default and forced mode; on the binaries before `66716eed88` 3 of
4 and 1 of 1 fail.

## `GH-*` outputs and forced mode, at `db189714a1` [R: `m/ghdiff-tip3-vs-{tip2,base}-*.txt`, `m/forced-tip3.txt`]
- 259 files, 1638 cases. Against `tip2-bin` only the four new files with a changed outcome differ; against `base-bin` the
  list is tip2's plus those four; the runner's "not met" lines are the same as tip2's.
- The 30 new test files of the session in the verifier's mode forced: 0 failures (the 31st, `-ok-value`, too).

## Run T5 at `db189714a1` [R: `m/edg-suites/runs/T5`: `cmp.txt`, `boxcmp-J.txt`]
Six suites, `edg_x86_64` and `_cp`, 14 jobs. Run J's six and five differences (the 12 cases' outputs equal to J's), and the
new cases without a recording (26 per configuration). **One other difference:** `GH-spec-only-using-friend-ok` 4 failed
under `_cp` (commit `66716eed88`): that configuration recompiles the generated C++, which has no ghost code, and the front
end's own using-declaration (bug 0034, `base-bin` too) then reads `h(1L)` as the friend; clang++-21 and g++ read the erased
program as the fork reads the ghost one. Fixed on your word by `0d9c8687ea`. **T5 was not repeated:** nothing under
`src/`, `include/` or `lib_src/` changed after `db189714a1` (tests, recordings and `ext_intf.rst` only).

## Recordings and the final `changes` run [R: runs `RW4`, `V3`]
- `RW4` (`edgy -W` at `e5ec37889c`, the 7 files): no override recording; the refusals' recorded errors read; `-W`'s
  re-sort of `changes.log` undone (old order, one line inserted). The committed files equal the suite tree's.
- `V3` at `9a224d16f2`: `changes` 0 differences; `GH*` 1683 of 1683 `PASS` (`edg_x86_64`), 1488 of 1488 (`_cp`):
  `V2`'s plus 26 and 25.

## Checks at `9a224d16f2` [R]
No attribution trailer in `707518db46..HEAD`; no added line in `src doc tests` holds `cerastes`; `il_def.h` unchanged;
`f6ef17b29e` `0fb5ec0fc8` `602e10f496` `c8a18a5c47` `707518db46` `6c9d69db9f` are ancestors.

## Item 4: the other five configuration pairs, 7 new files [R: runs `N3-*`, `m/edg-suites/measure3.txt`]
`edg_x86_32`, `macos_like`, `windows_like`, `variants` (each with `_cp`): all `PASS` (26 cases; `_cp` 25).
`edg_legacy` / `_cp`: `GH-spec-only-using-friend-ok` 3 `FAIL`, `GH-spec-only-using-friend` 2 and 3 pass with other output
("detected during instantiation"). Cause: Sun mode does not scan template definitions; with `--parse_templates` the
legacy build gives all cases as elsewhere (probed directly). Fail-closed. Left as it is (your word); one paragraph added to
`m/upstream-section.md`.

## Not run
clang4; a documentation build (`ext_intf.rst` is not built here).

## Left for the cleanup
No process or container of mine is running. Image `ghcr.io/edgcpp/dev-env` (4.39 GB), `m/edg-suites` (23 GB),
`m/upstream0033` (5.0 GB), `m/nomsft3`, `m/stock`, the `*-bin` directories, `m/probe`, `m/recordings`.
State: `edg-fork-m-state.md`.

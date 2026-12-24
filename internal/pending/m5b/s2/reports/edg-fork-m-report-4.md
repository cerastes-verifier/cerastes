# edg-fork-m-2, report 4 (2026-12-23 20:34Z): the last merges, the checks, run T2, the recordings

## Outcome
- **Final tip: `m5b-asm` = `707518db462dd539b3c027dac825e4f2b4416217`** (worktree `.claude/worktrees/m5b-asm`, clean).
  Not pushed. `cerastes` and `cerastes-m5b` are still at `088182e8b1`; `cerastes-1021` is at `602e10f496`, untouched.
- **The changes-only repeat at that tip (run T6): 0 differences from the expectations, both configurations** [R]. Every
  output of the `changes` suite that run J also has equals it, except case 4 of `GH-first-decl-ok` and `GH-first-decl-clang-ok` under `_cp` (`FAIL` ->
  `PASS`, the two expectation lines that `9d5ba17d6e` removes).
- **Run T2 (`645ed75862`, six suites): the other five suites show exactly run J's differences** (the same 11 `+/-`
  entries), and every case's status and output there equals run J's [R: boxcmp]. They were **not rerun at the final
  tip**: the later commits touch no file under `src/`; outside `tests/tests/changes` and the `_cp` `changes.log` only
  `util/eccp.sh`, which learns two option names.
- **Run T2 found three defects of the session's tests that no local run can see; all are fixed** (below).

## Commits after `67a4eb8498`
| commit | what |
|---|---|
| `2b1f5a324c` | merge `cerastes-1021` (`602e10f496`); no conflict, tree = `merge-tree`'s |
| `aea703cb2d` | merge `cerastes-1021-fntype` (`c8a18a5c47`, itself the merge of `cerastes-1021` into it); tree unchanged (`3ce317897c`) |
| `645ed75862` | `GH-pp-separate-conflict`: `//type:fn` -> `fc` (exit 4 is `CATASTROPHE` for `fn`); your yes |
| `2c2bc4c830` | `util/eccp.sh` passes `--list_preprocessing_events` and `--separate_pp_tokens`; your yes |
| `6e44254d12` | eight C tests renamed to `-c` stems; three comments that named an old file reworded; your yes |
| `2484b3cc95` | `//require:DO_IL_LOWERING 1` in `GH-pp-events-ms`, `GH-pp-events-preinclude`, `GH-predicate-instance`, each in place of a blank comment line; your yes |
| `707518db46` | the recordings: 266 files in `.rto` directories of this session's tests, and 5 lines in `edg_x86_64_cp/changes.log` |

## The three defects
1. **`eccp` refused both new options**, so every `GH-pp-events*` and `GH-pp-separate*` case failed in EDG's harness
   (the two `fn` tests "passed" on the driver's own error). The local runners call `cpfe`.
2. **Eight stems were shared by a `.sft.c` and a `.sft.cpp`**, which then share one `.rto` directory and one result
   archive; `edgy -W` refuses that (`Duplicate recording test`).
3. **Under `_cp` the harness runs the front end again on the generated C++**: events listed twice, `pre.h` included
   twice (a redefinition), and no `eok_bool_cast` in the listing.
Renamed: `GH-pp-{events,events-attributes,events-chain,events-chain-limit,events-chain-shared,events-directives,separate,wrap}.sft.c`
-> `...-c.sft.c`. Nothing else named them (no pending-change note, no `ext_intf.rst`, no `match_regex`).

## The session's cases (run T6) [R: runs/T6/session-count.txt]
| | `edg_x86_64` | `edg_x86_64_cp` |
|---|---|---|
| session tests / declared cases | 50 / 161 | 50 / 161 |
| ran, all `PASS` | 50 / 161 | 46 / 156 |
| `REQUIREMENTS NOT MET` | 0 | 4 tests / 5 cases |
| all `GH-*.sft` cases that ran (all `PASS`) | 1503 | 1311 |
Not run under `_cp`: `GH-pp-events-attributes-scan` (1), `-ms` (1), `-preinclude` (2), `GH-predicate-instance` (1).
`GH-pp-events-preinclude` ran under `edg_x86_64` only (2 cases); `GH-pp-events-chain-limit` (`.c` and `.cpp`) ran.

## Checks at `2b1f5a324c` (same `src/` as the tip) [R]
- Merge step: of the 11 `GH-pp-separate*` / `GH-pp-wrap*` files it touches, 27 cases fail on the parent and all pass on
  the merge (`cpfe`, `cpfe-cp`); build with 0 `warning:` lines.
- `cerastes-1021-fntype` at `c8a18a5c47`, built: against the pin's binaries only the 14 `GH-typedef-fn*` files differ.
- All `GH-*.sft` (229 files, 1503 cases), `m/base-bin` against the tip: only tests of this session differ
  (`m/cmp-tip3.txt`).
- Forced verifier's mode: 84 `fn`, 64 `fp` runs. One entry, not a finding: `GH-pp-separate-conflict-ok` case 2 is
  `--old_c -E`, which the mode's `--clang_version` contradicts.
- The auditor's fuzzer, 1,000 new seeds in each of EC, CC, CX, EG: 0 chain, count or pragma violations, 0 internal
  errors (about 55% of the programs are errors, as before).
- Ancestors of the final tip: `602e10f496`, `c8a18a5c47`, `76cfd06573`, `f6ef17b29e`, `0fb5ec0fc8`, `088182e8b1`. No
  trailer, no `cerastes` in an added line.

## For you
- Message numbers at the tip: `ec_spec_only_not_alone` 3656, `ec_pp_value_wraps` 3657,
  `ec_cl_separate_pp_tokens_incompatible` 3658, `ec_pp_output_line_ends_in_backslash` 3659 (on `cerastes-1021`: 3634,
  3635, 3636).
- A later local run with `tools/sft2.py` will report the `fc` test as failing (it knows only `fn` and `fp`).
- Upstream draft paragraph for the driver change: `m/upstream-section.md`.

## Left
Nothing of mine is running; no container is left (T2 to T6 ran with `--rm`). Kept: the pinned `dev-env` image,
`m/edg-suites/` (clone `tree`, holding one unreferenced throwaway commit `404d0b2b03` used to try the require lines;
`runs/J`, `T2` to `T6`), worktree `m5b-asm`, builds `m/asm/stock`, `m/fntype` (its temporary worktree is removed).

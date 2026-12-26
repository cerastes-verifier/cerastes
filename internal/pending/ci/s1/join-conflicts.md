# Trial merge of `ci` and `s15` for the combined full check

## Merge 1: `ci` at cb7bdb8383 with S15 at f2e388f863

- Branch `join-ci-s15`, worktree `.claude/worktrees/ci/build/ci/s1/join-wt`.
- Parents: cb7bdb8383 (`ci`), f2e388f863 (S15's last code commit). Merge base: 813b96edfc (S14 session 2 closed).
- Merge commit: eb98c6efed001ae79014a4e94179058388c540a7
- Final head of `join-ci-s15` (after merge 2 below): **994d35924bf54655c45267594774710ff5db8b06**
- NEEDS A RULING entries in either merge: none.
- Conflicted files: 1. Hunks: 1.

### NEEDS A RULING

None.

### The one conflict: `scripts/viper_mutate.py`, `load_case` (lines 976 to 979 of the merged file)

The two sides changed adjacent lines, not the same line.

| | S15 (f2e388f863) | `ci` (cb7bdb8383) |
|---|---|---|
| the `if positive and not ...` condition and its message | widened to "a kept walk of an asked walk class, or a freeze of an asked freeze class"; message "... holds no kept walk and no freeze" | unchanged |
| the `return Case(...)` line below it | unchanged | `set()` became `Counts()` |

What stands now:

```python
if positive and not (classes & set(WALK_CLASSES) and walk_shapes(text.split("\n")).walks
                     or classes & set(FREEZE_CLASSES) and freeze_shapes(text.split("\n")).freezes):
    return "expect: verified, and its Viper holds no kept walk and no freeze"
return Case(rel, mode, text.split("\n"), map_text, parse_map(map_text), Counts() if positive else expected_mapped(exp, rel))
```

That is S15's condition and message, and `ci`'s `Counts()`.

### Changed by both sides, merged by git without a conflict

For each file, the sorted added and removed lines of each side are the same before and after the merge, so no line of either side was lost or altered.

| file | `ci` (+/-) | S15 (+/-) |
|---|---|---|
| `scripts/check.sh` | 100/2 | 2/2 |
| `scripts/run_tests.py` | 217/37 | 10/1 |
| `scripts/test_run_tests.py` | 1535/50 | 18/1 |
| `scripts/test_viper_mutate.py` | 192/10 | 108/2 |
| `scripts/viper_mutate.py` | 54/38 | 116/6 |
| `tests/README.md` | 58/5 | 6/4 |
| `internal/notes/m4.8.md` | 1/1 | 5/0 |

`check.sh` holds S15's floors (`VIR_CASES_MIN=5497`, `VIR_REJECTIONS_MIN=1717`) and `ci`'s keep-going block.

The other expected meeting points (`verifying.adoc`, `encoding.md`, `questions.md`, the other notes, `status.md`, `handoff.md`, `plan.md`) had not been changed by `ci` at cb7bdb8383, so they carry S15's text. Those that `ci`'s next commit changes meet in the second merge.

### What changes for S15 in `viper_mutate.py` (not a conflict, read it before quoting freeze results)

`ci` changed the mutation verdict from sets of (category, file, C line) to counts of the reports the driver would print. Reports that agree in category, file, C line, message and note are one.

- S15's four freeze classes need no edit. `freeze_mutants` only builds mutants, and they are judged by the same `mutate_case` and `judge` as every other class. No S15 line builds a set of expected or base errors, and no S15 line calls `judge`, `expected_mapped` or `map_errors`. The merged `load_case` gives a `verified` case `Counts()`.
- Counts can only find more differences than sets. A freeze mutant that was "killed" stays killed. One that was a "survivor" may now be killed, so survivor numbers S15 measured with set comparison may be too high.
- A base whose report counts differ from the test's `expect:` lines is now an invalid base and is not mutated.
- The first two points come from reading the code and running the unit tests. No freeze mutant was run through Silicon on the merged tree.

### Checks on the merged tree

On merge 1:

- No conflict markers. `git diff --check` flags only trailing whitespace in S15's own committed spike outputs (`internal/pending/s15/planning/spikes/out/*.vpr`), and nothing outside `internal/pending/s15`.
- `py_compile` on the 13 changed `.py` files, `bash -n scripts/check.sh`: pass.
- `run_tests.py --check-headers` (tag registry from the `ci` worktree's build): 14258 of 14258 ok, 0 orphan goldens.
- `test_viper_mutate.py`: 123 tests OK, 12 skipped. `test_check_parts.py`: 67 OK. `test_ci_rerun.py`: 42 OK.
- `test_run_tests.py`, 19 classes (both sides' harness classes and those using `viper_mutate`): 329 tests OK, 2 skipped.
- `test_lint_mutate.py` and `test_lint_viper.py`: **not completed**, I stopped both. `test_lint_viper.py` had run 14.5 minutes with 1862 passes and skips and no failure. Neither lint file is changed by `ci`; `lint_viper.py` imports `run_tests.py`, and the 14 names it takes from it all exist in the merged file.

## Merge 2: the result of merge 1 with `ci`'s final commit 3ca6d8bc9e

- Parents: eb98c6efed (merge 1), 3ca6d8bc9e (`ci`, Part F: the preprocessor rules (d), (f) and (i) of decision 0011 item 4).
- Merge commit: 994d35924bf54655c45267594774710ff5db8b06
- Conflicted files: 1. Hunks: 1.

### NEEDS A RULING

None.

### The one conflict: `internal/notes/m8.md`, end of file

Each side appended a section of its own at the same place. S15 had "## From S15 session 1 (2026-12-25; record 0078; all fail closed)"; `ci` had "## From the CI side session (2026-12-25)". Both stand whole, S15's first, one blank line between.

### Changed by both sides, merged by git without a conflict

S15's added and removed lines are the same before and after in every file below, so none of them was lost or altered.

| file | `ci`'s final commit (+/-) | S15 (+/-) |
|---|---|---|
| `scripts/test_run_tests.py` | 30/5 | 18/1 |
| `tests/README.md` | 3/1 | 6/4 |
| `doc/modules/ROOT/pages/verifying.adoc` | 11/4 | 4/4 |
| `internal/encoding.md` | 3/3 (near line 2916) | 44/4 |
| `internal/questions.md` | 20/0 | 21/0 |
| `internal/notes/m8.md` (the conflict above) | 5/0 | 11/0 |

In `questions.md` S15's sections stand before "The CI side session".

S15 did not touch `src/backend/annotation_checks.cpp`, `src/backend/pp_scan.cpp`/`.h`, `src/driver/selftest.cpp` or `.gitattributes`. (S15's `selftest.cpp` changes are in `src/viper/`.)

### What `ci`'s final commit brings to S15's tree (not a conflict)

New rules in the front end refuse more preprocessor constructs. Read only, not run: the 253 test and example files S15 added or changed hold no `#if`, `#elif`, `#define` or `##`, and include only `cerastes.h`, `limits.h`, `stddef.h`, `stdlib.h`, `string.h` and `vlibc/string.h`. `ci`'s 39 new test files use no `const`. So I expect no interaction, and the combined check is what shows it.

### Checks on the final head

- No conflict markers; `git diff --check` clean outside `internal/pending`.
- `py_compile` on the 16 changed `.py` files, `bash -n scripts/check.sh`: pass.
- `run_tests.py --check-headers`: 14297 of 14297 ok, 0 orphan goldens.
- No class or method is defined twice in `test_run_tests.py`.
- `test_run_tests.py SystemFixtureTests SourceBytesOfTestFilesTests`: 10 tests OK, 5 skipped (no built tools in this worktree).
- Not run: any build (so no C++ was compiled, including `ci`'s `selftest.cpp` rows), any verifier or test-file run, the doc build, `check.sh`.

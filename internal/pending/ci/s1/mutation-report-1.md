# mutation (Part E): `viper_mutate.py` compares counts

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci. [R] = read or run by me this session, [I] = inferred.

## Result
Built and tested (115 tests OK). The proof gives the seven expected flips **and 19 more** (finding 1); none is a
regression, and I did not tune anything. No counsel call.

## What "one error" is, as built [R]
One report the driver prints. `src/driver/report.cpp` `map_errors` (137-273) maps each Silicon error to a row and then
`std::unique`s by `render_error`: `file:line: error: category: message` plus the note line. So two Silicon errors, even at
different Viper lines, with equal (category, file, C line, message, note) are one. The harness (`run_tests.py`
`compare_errors`) consumes one report per `expect:` line, so two `expect:` lines at one line are a count of two.
The count per (category, file, C line) is the number of distinct (message, note) there.
This differs from the plan's wording "distinct Silicon errors": raw errors would not match the `expect:` lines of tests
whose rows merge.

## Files and functions
`scripts/viper_mutate.py`: module docstring (verdicts, `measure-dropped`), `import collections`, `MapRow` (new field
`note`, default ""), `parse_map` (keeps field 8), `Counts` (new alias), `map_errors` (returns a Counter), `changed` (new,
formats `permission@L104 (2 -> 1)`), `judge`, `judge_measure`, `expected_mapped`, `Case.expected`, `load_case` (one
line), `mutate_case` (base check; a `verified` base must verify); annotations only on `measure_rows` and
`unselected_terminations`. Not touched: `CLASSES`, `WALK_CLASSES`, `generate`, `walk_mutants`, any generator, `Result`,
`load_results`.

`scripts/test_viper_mutate.py`: 15 new tests (`CountTests` 8, `MeasureCountTests` 2, `CountedCaseTests` 4,
`OldResultTests` 1). Four existing tests changed, only their expected values from a set to a Counter:
`test_two_marked_rows_of_one_line_are_told_apart_...`, `test_an_error_at_a_line_the_map_does_not_explain_...`,
`test_the_expected_errors_hold_their_rows`, `test_a_verified_test_is_a_case_only_...`.

## Proof [R]
Same private Viper (`build/ci/s1/mutation/vpr`), default classes and `--rows expected`, seed 1, `--jobs 2`.
252 mutants and 5 bases each; all 5 bases good in both; no invalid.

| tool | survivors | killed (lost / new) | time |
|---|---|---|---|
| HEAD | 241 | 11 (2 / 9) | 2469 s |
| new | 215 | 37 (16 / 21) | 1975 s |

| test (`pred_pair_...`) | mutants | survivors/killed before | after | flips survivor -> killed (Viper line) |
|---|---|---|---|---|
| places_apart_second_holds_first (L86) | 58 | 56/2 | 51/7 | assert-dropped 338 (lost 2->1); guard-true 337, 339, 340, 342 (new 2->3) |
| places_apart_first_holds_second (L104) | 58 | 58/0 | 54/4 | assert-dropped 466 (lost 2->1); guard-true 464, 465, 467 (new 2->3) |
| places_apart_parameter_holds_place (L124) | 42 | 40/2 | 37/5 | assert-dropped 603 (lost 2->1); guard-true 602, 605 (new 2->3) |
| places_retie_first (L68) | 47 | 43/4 | 36/11 | assert-dropped 218, 220 (lost 4->3); guard-true 219, 221, 223, bound-widened 208, 216 (new 4->5) |
| places_retie_second (L78) | 47 | 44/3 | 37/10 | assert-dropped 304, 306 (lost 3->2); guard-true 303, 305, 308, bound-widened 293, 301 (new 3->4) |

No mutant went from killed to survivor. Seven stayed killed but changed kind `new` -> `lost`: assert-dropped 343, 606,
222, 224, 309 and conjunct-dropped 343, 606 (V lines). Each dropped a row and also raised a new error elsewhere; the set
comparison saw only the new one, and now the lost count takes precedence.

## Findings
1. **19 flips beyond the expected seven** (15 `guard-true`, 4 `bound-widened`), all `new`. In each, the mutant
   **strengthens** a row, which then fails with a report of its own on a line that already expects errors; sets merged it.
   This is the briefing's second shape. I reran 6 of the 19 alone (V337, V223, the four `bound-widened`): each extra is a
   distinct message, reason `assertion.false` [R]; the other 13 I did not rerun [I same]. The expectation "nothing else
   changes" held for the drop mutants only, which is what M4.7's lane ran [I from its report's wording].
2. **`bound-widened` can strengthen.** Its description says "a weaker row", but the four flipped `<` stand in the guard
   of a `==>`, where raising the bound strengthens. Generator: not mine to change.
3. **Consequence for `--owed`:** a group is not owed if any mutant of it is killed, so such strengthening kills now
   remove groups from the owed list. That kill says a test notices a stronger row, not a dropped one [I].
4. **Not mirrored (older, unchanged):** the driver turns an error with the wrong reason on a row, or a timeout, into a
   tool failure; the tool counts it as a report. Equal counts would then read `survivor` although the test fails (a false
   survivor, never a false kill) [I from code]. Also the tool compares file names as strings, the harness with
   `same_file`: a header expectation spelled relatively against an absolute map path gives an invalid base, loudly [I].

## Commands [R]
- `python3 scripts/test_viper_mutate.py`, first run after the code change: 100 tests, 4 failures (set vs Counter), 35 s.
  **Against the rules:** that run was not in `memrun`, and `SiliconTests` hard-codes 4 jobs while my share is 2.
- Later runs: `MEM_ONE=12G memrun python3 build/ci/s1/mutation/selftest_2jobs.py scripts` (the same suite whole,
  `mutate_case` clamped to 2 jobs): 115 OK, 39 s; final run against the current tree: 115 OK, 46 s, nothing skipped.
- `python3 -m py_compile` on both files: ok.
- `python3 build/ci/s1/mutation/sensitivity.py $W`: six deliberate breaks (raw error count, note dropped, `judge` on sets,
  `judge_measure` on sets, base check on sets, verified base not required) each fail at least one new test.
- `memrun python3 scripts/regen_vpr.py --out build/ci/s1/mutation/vpr -j 2 --only <five tests>`: 10 of 10 written.
- `bash build/ci/s1/mutation/proof.sh`: exit 0 both tools. `compare.py` (output in `compare.txt`), `check_extra.py`.

## Not run
`--rows all` (2,676 mutants per tool); no other tests than the five; `run_selftests.py`, `check.sh`.

## Caveats
The tool imports `scripts/run_tests.py`, which the harness agent was editing while I ran; the proof used the working
tree's version. `build/ci/s1/mutation/vpr` came from the worktree's `build/cerastes` as it stood at 14:30.

## Outside my files
`internal/notes/m4.8.md`, the entry "`scripts/viper_mutate.py` compares sets" (about line 524): done by this part; the
orchestrator may strike it and note finding 2. One sentence in `owed_report` ("Silicon reports exactly the base's
errors") is still loose wording; I left it.

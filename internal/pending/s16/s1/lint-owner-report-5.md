# lint-owner-3 report 5 (S16 s1): part 2, the lint of Commit 3

**Outcome.** Both older false refusals that block lane C are fixed, uncommitted in the s16 worktree's `scripts/` on top of part 1. Patch:
`L/part2.patch` (over `refs/tmp/s16-s1-l2`: the 4 scripts and 8 new files in `scripts/testdata/s16/`); hashes `L/part2.sha256`.
**`test_lint_viper.py` was NOT run to the end on these files** (stopped at your order after about 13 minutes); lint-owner-4 runs it.

`S` = `build/s16/s1`; `L` = `S/lint-owner-3`. [R] = output produced or code read this session; [I] = inferred.

## 1. What changed
- **(a) the empty case split.** `ro_empty_split`: `if (a == b) { }` on one line, empty body, both operands `Ref` variables of the method
  (signature or `var x: Ref`), admitted only while a holder's rows wait for their call. `ro_boundary` itself is unchanged. A body, `true`,
  `null`, `!=`, an `Int`, an undeclared name and an expression are still refused.
- **(b) blanked loop rows.** `lint_predicate_loops` calls `viper_loops(.., blank_ok=True)`. A header line that is no row still stops the
  reading. It concerns only loops with no predicate instance: the front end rejects an instance loop in a function that holds a literal
  [R: probe `L/b/p/predlit.c`].
- `lint_mutate`: `s16-split-filled`, `s16-split-operand`. No class for (b): such a file was refused whole before, so no mutant can regress;
  unit tests show the predicate rules now judge the loop.
- Testdata (real emitter output): `ro_split{,_wrong}` (lane C's `heldgroup_alias_reads_holder_callee{,_wrong}.c`), `loop_blank` (self-test
  `s16c_t_loop_continues`), `loop_blank_literal` (a predicate, a literal and a loop). All four are refused by the part 1 lint and clean now.

## 2. What ran [R]
| proof | result |
|---|---|
| S16 test classes of part 2 and `S16ClassTests` | 8 OK |
| `test_lint_mutate.py`, whole, final part 2 files | 104 OK (236 s) |
| `test_lint_viper.py`, whole | **not run to the end**: stopped, 1,946 tests passed, no failure or error up to then |
| full lint, `lint_viper` f1418d6b805d (`L/b/fulllint.out`) | lane C's 26 tests (52 files) and 23 `s16c` cases: 0 refused |
| same run: files with read-only rows or a predicate loop (base suite 935, self-test 134, c2 suite 943) | 0 refused |
| same run: lane A 90 + 22, B 295, c2 changed/new 36 + 12, base sample 1,126 | 0 refused |
| same run: il-analyst-c3's 42 probe files | 2 refused (`a2_c2_shapes`, base and mine copy; the base lint refuses them too). Part 1 refused 8 |
| `lint_mutate --new <final> --base <HEAD>` and `--base <part 1>`, 12 files (`L/lm2/`, `L/lm2-*.out`) | regressions 0 both |

In the `lint_mutate` runs: `s16-split-operand` mutants are refused at the rows' line, not at the split's; and "10 rows not read" comes from 4
base predicate files (`ghost_getter_*`, `lemma_loop_sum_dispose`) in the mutator's own coverage count, not from this change.

## 3. Deviations to report (not built)
- A call with two atoms on different roots writes `if (lvloc(block_of(x)) == lvloc(block_of(y))) { }` at the same place [R:
  `lower.cpp`, the call's "case splits" step]. A holder making such a call would still be refused [I: not probed; no test or file has it].
  The briefing's "both operands references" is read as two `Ref` variables.
- Other `viper_loops` callers without `blank_ok` are still unprobed (report 3).

## 4. For lint-owner-4
Part 1 and part 2 files are separable: part 1 = `L/p1/*.py` = the snapshot [R: compared]; part 2 = `L/part2.patch`. Both long scripts must
run once on the final files after the Audit L2 fix (`test_lint_mutate.py` 104 OK above is on the files before that fix).

No Silicon. Processes: none left (group 372757 killed and checked; `L/tmp` removed).

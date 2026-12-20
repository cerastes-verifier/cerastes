# il-analyst-b (M4.6 session 8): Commit B, the VIR self-test cases the Linux nightly refused

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `il-analyst-b`: report `$S/il-analyst-b-report-<k>.md`,
state `$S/il-analyst-b-state.md`, scratch `$S/il-analyst-b/`. **Machine share: 2 verifier runs; builds `-j 6`.** Your
files: `src/viper/selftest_cases69.inc`, `selftest_cases70.inc`, `selftest_cases72.inc`, and the self-test's writer
(`src/viper/selftest.cpp` or wherever a lowering case's `.vpr` first line is written). Nothing else.

**Why.** `check.sh` runs `scripts/run_tests.py` over the VIR self-test's `.vpr` files. In the nightly 50490091122 every
Linux test slice failed there (the macOS slices stopped earlier and will meet it next):
- **18 cases** have a description that starts `twin: `; a case's description is its `.vpr`'s first line, so the harness
  reads `// twin: ...` as a header and refuses the file ("bad header: L1: `twin:` does not apply to .vpr files"): those
  cases have never run in Silicon. 13 in `selftest_cases70.inc` (Commit 8, Part H: `hc_calloc_wrong_value`,
  `hc_malloc_loop_no_zero`, `hcstr_calloc_strlen_wrong`, `hcstr_calloc_strlen_vacuity`, `hcstr_malloc_no_terminator`,
  `hcstr_malloc_built_wrong`, `hcstr_calloc_overwritten`, `hcstr_calloc_offset_end`, `hcstr_calloc_freed`,
  `hcconst_malloc_16_at_k`, `hcconst_calloc_16_nonzero`, `hcconst_calloc_16_leak`, `hcconst_malloc_2_at_k`) and 5 in
  `selftest_cases72.inc` (session 7: `mb_entry_lit_store_argv`, `mb_entry_lit_wrong`, `mb_entry_lit_store_literal`,
  `mb_range_lit_write`, `mb_range_lit_consume`; check the names against `grep -l '^// twin:'` of a fresh output).
- **4 cases expect fewer errors than Silicon reports** (each program really fails at more places; session 6's check
  compared only the first error). The orchestrator ran the tip's output in Silicon with line 1 reworded
  (`$S/selftest-new-run.log`, the `.vpr` files in `$S/selftest-new/`): `hc_malloc_read_before_write` (+L72, L78, L79),
  `hc_malloc_loop_no_zero` (+L106), `hcstr_malloc_no_terminator` (+L179, a flag quantifier), `ro_contract_oob`
  (`selftest_cases69.inc`: the framing assert at L90 fails on both conjuncts, `0 <= offset` and `offset < 4`).
  Every other new case of sessions 6 and 7 passed (86 of 90).

**The work.**
1. Reword the 18 descriptions so none starts with a header key (`twin`, `expect`, `mode`, and the other keys of
   `tests/README.md`'s header grammar): e.g. "the twin: ..." or "must fail: ...". Change no case's program.
2. For each of the 4 cases, read the program's Viper and the extra error, and say in your report why each extra error
   is a true failure of the wrong program (an uninitialized read whose value is then checked, a second conjunct of the
   same framing row, ...). Then make the case expect exactly what Silicon reports (the `Kit` calls `fail`, `fail_only`
   and kin: read how they print `// expect:` lines). **A missing expected error or a case that verifies is a STOP**:
   report it, change nothing. This is question 160's rule (a new case's expectation corrected after its first run):
   put the reason in the case's description or a comment beside it.
3. **Guard** in the writer: a lowering case whose description starts with a header key (`<key>:` for every key the
   harness reads as a header in a `.vpr`; take the list from `scripts/run_tests.py`, cite the line) is counted as a
   problem of the self-test (the self-test then ends with "N problems" and `check.sh` fails), so this cannot recur.
   Show the guard catching a probe description in a scratch build or a throwaway case you then remove.
4. Build under the lock, freeze into `$S/frozen/b/` (sha256, README last). Self-test into `$S/il-analyst-b/st/` (0
   problems); `diff -r $S/base/st $S/il-analyst-b/st` (the base agent's output, when `$S/base/DONE` exists; else against
   `$S/selftest-tip/`, the tip's output): only the 18 first lines and the 4 cases' `expect:` lines may differ (list
   them); `CERASTES_JOBS=1 python3 scripts/lint_viper.py` over the 22 changed files (0 refused); `scripts/format.sh
   --check`. The Silicon run of the 22 changed cases is the orchestrator's (the one runner): hand back when the above
   is done.
Report 1 and hand back.

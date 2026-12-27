# test-mutator-b, M4.5e1f s1: report 2 (item 2). Binaries S/frozen/a1 and S/frozen/base; harness and tests S/a1-wt (4d9d16019c)

## (a) The new and changed tests (58 files: 53 tests, 5 viper-smoke headers), 00:04Z to 00:09Z
191 passed, 0 failed, 0 skipped; native-ok clang 38, GCC 38. Every `expect:` line held, the three element_array tests and the
changed branch twin among them. Log: S/test-mutator-b/a-run.log.

## (c) The smoke sweep (literal probe after every least statement, one probe a run, frozen emitted text)
Tool: S/test-mutator-b/probe.py (g = the `if` around the marked row that opens after the statement), sil.sh (1 prover).

| set | files | probes | reported | unreported |
|---|---|---|---|---|
| new tests (c23; statement lines identical in c++20) | 48 (5 hold none: 394 pair, const pin, loop pin, write_through) | 198 | 198 | 0 |
| V-A's other programs (S/a1/v-a.txt; F3 is in the row above) | 11 (c23 where the modes agree; .cpp c++20) | 24 | 12 | 12, all explained |
| il-analyst-T's self-test files | 48 (the other 7 of 55 hold none) | 130 | 130 | 0 |

In the must-fail cases the check asks for the error at the probe's own line.

The 12 unreported:
- atoms_empty_range.cpp (4): the calls pass (nullptr, 0): the count is the constant 0 (and the atom's guard false), so
  `C > 0` is false and the statement is `false ==> ...`. Reachable, nothing to cut.
- atoms_empty_range_wrong.cpp (2), atoms/null_c_reads_range.cpp (2), atoms/null_cpp_reads_range.cpp (2): the expected
  error (null pointer with count 3 or 1) is the shape row, which stands before the statement and ends the path.
- pure_keep_fact_owns_alias.c (2): `b == a`, `(c == 0 || reads_range(a, n))` and `owns_range(b, n)`: `c != 0 && n > 0`
  is contradictory in the caller's own `requires`, so `g && C > 0` is unreachable. The `c == 0` path does reach the
  statement with `n > 0`: a supplementary `assert !(C > 0)` is reported on both (S/test-mutator-b/smoke-va/extra/).

For the orchestrator (the net's wording, not the proof): the statement stands outside the atom's `if`, so it is also
inhaled on the `!g` paths; the guarded probe `!(g && C > 0)` never tests those. A second probe `!(!g && C > 0)` would.
In this sweep only pure_keep_fact had a reachable `!g` path with `C > 0`, and it was covered as above.

## (b) The Silicon set, 00:34Z to 00:46Z
64 files: V-A's 11 other programs and the 53 new or changed tests (F3, V-A's 12th, is among them), `run_tests.py -v -j 3`,
base then new, back to back on this machine; every `cerastes verify` timed (S/test-mutator-b/side.py, timed.sh).
124 runs a side. V-A is S/a1/v-a.txt (20 files, 12 programs), the list swept above.

- New: 206 passed, 0 failed, 0 skipped.
- Base: 112 passed, 94 failed; all 47 failing files are new or changed tests (the features' positives and twins, and F1
  to F3). The 11 other V-A programs are at their `expect:` lines on both.
- §5 (new <= 1.5 x base + 10 s): no (file, mode) is over; no repeat run needed. Closest: range_least_fnptr_vacuity c23,
  4.9 s to 14.1 s (limit 17.4). Largest new time 17.2 s (range_least_struct c++20, base 7.7). Sums: base 840 s, new
  1306 s; the load was higher in the new half (15 to 40 during base, 40 to 49 during new, with others' runs), so the
  comparison leans against the new binary. Table: S/test-mutator-b/times-table.txt.

## Runs and leftovers
At most 3 verifier runs of mine at a time, through memrun; `free -g` showed 41 GB or more available when read. Not on the
old computer. No counsel call. No file under tests/, scripts/ or src/ edited in item 2. No process of mine left.

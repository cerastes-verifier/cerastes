# mutator-78 report 1: the repair of the two tests of question 1978

Both parts are done and proved. Counsel calls: none. No `expect:` line changed, no golden, nothing committed.

## Files (worktree m4.5e3)
- `tests/long/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c`: line 11 `n == 4` (was `4 <= n`), line 6 (header) explains.
- `tests/run_contracts/atoms.cpp` (8 atom functions and main), new `tests/run_contracts/atoms_ranges.cpp` (the other 8 and main; `git add -N` done).
- `tests/run_contracts/atoms/null_{c,cpp}_{owns_range,reads_range,string,owns_string}.cpp`: `twin:` now atoms_ranges.cpp (8 files).
- Commit message draft: `build/m4.5e3/s2/mutator-78/commit.msg`.
- Not touched: `internal/notes/m4.8.md:476` and `m4.5e3.md` "For session 2" still list the split and repair as open; yours to close.
  `grep -rn atoms.cpp` over scripts, tests, doc, .github found nothing else to change; no count pin names these files.

## A. The heldgroup test
Cause (measured, C++20): the long query is the last one of `f`, the refutation of the false claim (`set-option :rlimit 0`, no
limit). Replaying Silicon's SMT log over z3 seeds gives a heavy tail; on a bad seed `smt.qi.profile` shows generations near 46 and
memory past 8 GB, the most instances in strcpy's two-variable copy quantifier. The explanation "a rest of symbolic length beside
the copied bytes" is my reading; what is measured is the effect of bounding `n`.

Variants, seed replay, runs over 3 s: today's 12/200 (seeds 24 to 223, the saved series; max 20 s); `m[2]` in the check 10/160; claim on `m[3]` 10/128 (the byte does
not matter); `n <= 4` 1/160; no `n` with `owns_range(m, 4)` 1/160 (with `m[2]` in the check 0/146); **`n == 4` (chosen) 1/448 (max 6.7 s)**.
Held to 3 local CPUs, 24 runs each of today's, `n == 4` and no-`n` all ended in under 10 s, so that reproduces nothing today.

What it pins (hand edits of the emitted Viper, new and today's text, same three results; `mutator-78/probes.py`, `a/probes/`):
- p1, the subtraction of the group's share dropped from `t__6`: one error, the precondition of `f_strcpy__2` (`lvloc` permission);
  the map tags that position `call.precondition internal ... L15 internal check`: the test turns red.
- p2, the literal's third byte 99 -> 100 in `f`'s rows: the claim verifies: red.
- p3, p2 and strcpy's copy `ensures` dropped: the claim fails again, so it goes through the copy row.

clang4 (container e3-check, other users' load 17 to 90 on 172 cores; `run_tests.py -j 1` on one file, both modes per run):
| batch | new file | today's file |
|---|---|---|
| no load of ours | 10 of 10 pass, 28 to 32 s | 3 of 3 pass, 29 to 32 s |
| beside our `run_tests.py -j 16 tests/memory` (16 Silicon running) | 5 of 5 pass, 28 to 31 s | 1 pass 29 s; 1 FAIL, C++20 not finished in 900 s |
The first batch was meant to have five loaded runs; the load runner had a refused `--vpr-dir` and never ran, so they count as
unloaded and the second batch was made. The ten of the briefing: five unloaded and five loaded of the above.
The box runs were of the file before a last edit of the header sentence (line 6 only; the emitted C++20 Viper is byte-identical).
Logs: `mutator-78/box/logs/` (loop.log, loop2.log, atoms.log).
Local, final file: `run_tests.py --long` on it and its twin, 12 passed, 0 failed.

Back to `tests/memory/negative/`? It could (about 30 s for both modes on the loaded box, 300 s limit), but one seed in 448 still
took 6.7 s against about 1 s usual. I would leave it where 681 (a) put it until a full check or two has passed it. Not moved.

## B. atoms.cpp
| | today's atoms.cpp | atoms.cpp half | atoms_ranges.cpp |
|---|---|---|---|
| here, alone, verify | 93 s | 12 s | 20 s |
| clang4, alone | 134.5 s | 20.8 s | 53.2 s |
| clang4, beside the load | 288.5 s (limit 300) | 23.9 s | 47.7 s |
| run_contracts.py | | 0.8 s here, 1.1 and 1.4 s clang4 | 0.8 s here, 1.3 and 1.2 s clang4 |
Not run: the halves beside a load of our own on the workstation (my share was 2 verifier runs).
The halves are not equal (1 to 2.5); both are far under the limit, so I kept the split by kind of atom.

## C. Checks run
`run_tests.py --check-headers`: 14915 of 14915, 0 orphan goldens. `run_tests.py -j 2 tests/run_contracts`: 178 passed, 0 failed
(native-ok clang 37, GCC 37). `run_contracts.py` on both halves and `atoms/`: 25 passed. `test_run_contracts.py`: 71 OK. Eight
tree-reading classes of `test_run_tests.py` (LongTimeoutHeader, RealTree, SourceBytesOfTestFiles, SkipAllowlist, ProfileExclusion,
RealTagCoverage, VerifyOptionsHeader, RealHelperHeader): 70 OK. Not run: the whole script self-tests, check.sh.

## Left behind
On clang4 nothing: my `build/mutator-78` in the lane removed, lane `git status` clean, container runs only `sleep`. Here: no process
of mine; scratch in `build/m4.5e3/s2/mutator-78/` (132 MB, mostly SMT logs).

## Note of 2026-12-27, 14:35Z: the local z3 numbers above are wrong; see mutator-78-report-2.md
The watchdog killed z3 processes started by python3 or timeout between 12:44Z and 13:18Z, and seeds.py did not look at the exit
status, so killed runs were counted as finished. Wrong above: every seed-replay count and maximum (all variants), and "memory past
8 GB" (those two profile runs were killed by the watchdog, not by the memory limit; the run that finished used 113 MB at 4 s,
generation 46). Not touched: the clang4 runs, the Silicon runs here (p1 to p3, the 3-CPU runs, atoms), the test runs.
Rerun: today's old text 9 of 224 seeds not finished in 60 s; `n == 4` 2 of 448. The variants in the table were not rerun.

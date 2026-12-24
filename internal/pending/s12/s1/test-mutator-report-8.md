# test-mutator report 8 (S12 session 1): the 14 M4.7 pairs of rerun3.txt
- [R] All 14 report exactly their `expect:` lines on base3 and on new3 (every error compared, exit status too); the time rule holds on all (new - (1.5 base + 10 s) at most -13.8 s; sums 235.7 s base, 219.1 s new). No rerun for time.
- [R] Table: `test-mutator/rerun3.tsv`; runner `test-mutator/pair_run3.py` (`nice 10`, 3 at once, memrun), JSON in `test-mutator/rerun3/`. Load 42 to 66.
- [R] The runner's first version read `function-type: ... [postcondition]` without the row category and stopped on the two `_overrun` pairs: my error, not the binaries'. Fixed with `run_tests.function_type_row`; the stored outputs judged again, both sides ok.

# test-mutator-harness report 3 (the CI fix, edg-backend-ci2)

Outcome: all three pass. No edits. Every process I started has ended; build/vpr-regen and build/vir-selftest are deleted.

1. `python3 scripts/test_run_tests.py`: `Ran 1438 tests in 1196.771s OK (skipped=1)`, real 19m57s [R] (`build/m4.6/s6/test-mutator-harness/full3.out`).
2. `python3 scripts/test_check_parts.py`: `Ran 35 tests ... OK` (26 to 31 s) [R].
3. The static part's token-table path, run as check.sh:177-192 gives it [R]:
   - `build/vir-selftest` did not exist, so I made it as check.sh:160-162 does: `build/cerastes-vir-selftest build/vir-selftest`
     -> `4626 lowering cases written ..., 1282 rejection cases checked, 0 problems` (the existing binary, not rebuilt).
   - `python3 scripts/regen_vpr.py --out build/vpr-regen -j 2` -> `files expected 12078, written 12078, missing 0 (878 s at -j 2)`, real 15m14s.
   - `rm -rf build/vpr-regen/tests/long`, then `CERASTES_TOKEN_CORPUS=build/vpr-regen:build/vir-selftest python3 scripts/test_viper_tokens.py
     AllowListTests.test_the_corpus_of_the_table` -> `Ran 1 test in 122.123s OK`.

Incident (first regeneration attempt, discarded): `files expected 12078, written 11082, missing 996 (829 s at -j 2)`; every miss was
`could not be run (.../build/cerastes): [Errno 13] Permission denied`. `build/cerastes` was relinked by someone else during the run
(its mtime is 13:37 -0500 = 18:37Z, the run began 18:35Z). I deleted that corpus and ran the regeneration again; the second run has 0 missing
and `build/cerastes` kept its mtime throughout. The log of the first attempt is `build/m4.6/s6/test-mutator-harness/regen3-first-attempt.out`.
The binary I used (13:37) is whatever was linked at that moment [I: I did not check it against a source state].

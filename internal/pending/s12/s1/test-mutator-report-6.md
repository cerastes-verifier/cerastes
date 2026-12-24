# test-mutator report 6 (S12 session 1): SILICON_TIMEOUT_S 600 -> 1800, for a commit of its own
- [R] Changed: `scripts/run_tests.py` (the constant and a 2-line reason comment), `tests/README.md` "Time limits". `scripts/test_run_tests.py` unchanged: no self-test pins the value (they mock it, or use it as their own limit at line 17791). Not committed.
- [R] Readers of the constant: `run_silicon` in `run_tests.py`, and that line 17791. A timeout returns a failure before the expectation is read, so no program's outcome depends on it. `VERIFY_TIMEOUT_S`, the driver's 300 s, `timeout:` headers (301 to 3600) and `viper_mutate.py`'s own `timeout=300` are independent.
- [R] Affected classes (SiliconProverCap, NothingLeftBehind, SiliconExhaleMode, ClassifyRealSilicon): 67 OK. Whole `test_run_tests.py` (CERASTES_REQUIRE_E2E=1, CERASTES_JOBS=3, memrun): 1462 tests, OK, 1 skipped, 728 s.
- Left as history, not mine: decisions 0016 line 128 and 0057 line 137 ("the harness's 600 s limits are unchanged"); a new record line is yours if wanted.
- No self-test added that pins 1800 (your "nothing else"); say if you want one.

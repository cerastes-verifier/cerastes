# test-mutator-667b report 9: the full harness self-test, and the 0x80 pins under two locales

**1. `python3 scripts/test_run_tests.py -v`, directly on `build/`** [R: `test-mutator-667b/selftest-v2.log`]: `Ran 1448 tests in 1237.296s`, **`OK (skipped=1)`**: 0 failures, 0 errors. (The previous full run: 1 failure, `RealTagCoverageTests.test_every_back_end_diagnostic_has_a_test_or_a_reason`, fixed by the `STDIN_ONLY_TAGS` edit; the same 1 skip as before.) This run is after the STDIN_ONLY_TAGS edit and after all five pins.

**2. Tests of this item that hold a byte >= 0x80** [R: a byte scan of every new or changed `.c`/`.cpp`/`.h` under `tests/` and the doc examples]: exactly two:
* `tests/scalar/negative/config_read_hidden_paste_utf8_digsep.c` (2 bytes: U+00E9 in `0'é'`)
* `tests/scalar/negative/config_read_command_line_paste_gate_utf8.c` (4 bytes: U+00D7 twice, in the `verify-options:` line and in the `Pins:` comment)
Through c7 with the hook (`--cerastes_verify_selftest=silicon_timeout`), `LC_ALL=C` and `LC_ALL=C.UTF-8` (this machine's own is `en_US.UTF-8`), both modes: **the same outcome in all eight runs: `error #cerastes-config_macro_read` at line 10, 1 error** (the utf8_digsep test is read at its `#if`, the gate test at `DROP(Y)`). The complete output of the two locales is byte-identical (`cmp`) for each file and mode. I saw no #870 warning with these two. Also through the harness: `LC_ALL=C` and `LC_ALL=C.UTF-8` runner on c7 over both files: 4 passed, 0 failed each [R: `locale-probe.txt` and the two runner tails]. Caveat [I]: the box's container may have a locale (or no `C.UTF-8`) I did not try; the front end here does not depend on `LC_ALL` for these bytes.
Nothing of mine is running; no edit to `tests/` or `scripts/` was needed.

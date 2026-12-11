# test-mutator #3 (Part P), report 4, 2026-12-11: the setup-node SHA in scripts/test_run_tests.py

**Outcome: fixed; `CiGuardTests` OK (28 tests, 6.2 s); the whole `python3 scripts/test_run_tests.py` OK: "Ran 1320 tests in 526.705s ... OK (skipped=1)"** (started 05:59:02 UTC, wall about 9 minutes; output `build/m4.5f3/s2/test-mutator-p4/selftest.out`) [R].

Diff (scripts/test_run_tests.py only, 2 lines):
```
-                            ("setup-node", "949feb2413d6458794dcd2491c4babbbce0c15c1"),
+                            ("setup-node", "8fccf151e3ba8038c300f83b40c8fd1e94f9c5ce"),
-        sub("a local action", "actions/setup-node@949feb2413d6458794dcd2491c4babbbce0c15c1", "./.github/x")
+        sub("a local action", "actions/setup-node@8fccf151e3ba8038c300f83b40c8fd1e94f9c5ce", "./.github/x")
```
Grep of the old SHA (repo without .git, build, third_party; .github has none): only those two lines in scripts/ and tests/; the only other hit is
`internal/decisions/0001-toolchain-pins.md:28`, which records setup-node v7.1.0 `949feb24...` in its pin table (not under scripts/ or tests/; **not changed**, for you:
it now names a superseded pin, so the record's table wants the v7.2.0 SHA). docs.yml line 52 has the new SHA (`# v7.2.0`), as ci.yml 106 and 180; no guard in scripts/ or tests/ names
`setup-node` except test_run_tests.py:5617, :5629 and :4995 (the last reads the pin from ci.yml through `_ci_yml_pinned_action`, so it follows the bump by itself).
Note: my scratch directory build/m4.5f3/s2/test-mutator-p/ had been removed by someone (reports 1 to 3 and the state file remain); this run's output is in test-mutator-p4/. No process left running; no other change.

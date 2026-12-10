# test-mutator report 8: S60 smoke run, 51 files (2026-12-10)

`. build/env.sh; python3 scripts/run_tests.py -j 5 tests/viper-smoke/memory/s60_*.vpr` (no other runner active at start, checked with ps): **51 passed, 0 failed, 0 skipped**, exit 0 (log: build/m4.5f3/s1/test-mutator/s60-run2.log; 51 PASS lines [R]). Started 19:19:33 UTC; real 3m47.8s (user 30m09s). Every must-fail fixture failed with exactly its registered kind, reason and line; the 5 positives of b/c/d and the earlier a/e positives verified. No failure output to quote. No process left. The harness runs Silicon on the .vpr directly (no build/cerastes involved), so this run says nothing about the A2/A3 binaries.
Next: waiting for the Part A run (report 9).

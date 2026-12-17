# test-mutator-17 report 1: `same_file` resolves a relative expected path against ROOT

**Outcome: DONE.** The four vlibc path-pin tests (5 runs) now PASS unwrapped in W. [R: build/m4.6/s3/test-mutator-17/logs/four.log: "5 passed, 0 failed, 0 skipped"]

## Change
- `scripts/run_tests.py` `same_file` (about line 1203): equal normalised strings match as before; two relative or two absolute names that differ never match; a relative name against an absolute one matches only when `os.path.realpath(ROOT / relative) == os.path.realpath(absolute)`. A same-tail file under another root does not match. [R]
- `scripts/test_run_tests.py`: new class `SameFileTests` (8 tests, before `EvaluateDiagsTests`): equal strings, None, relative-matches-absolute-under-ROOT (both argument orders), same tail under another root does not match, different file under ROOT does not match, two absolute paths compare as strings, symlink real-path cases (both sides; mock ROOT), and a `compare_diags` case (absolute header matches the relative `@` expectation; the same tail under `/nonexistent-root` gives 2 problems). The existing tests are unchanged.
- Weakening checks (scratch copy, deleted): tail match (`endswith`) fails 3 tests; "always True for rel vs abs" fails 4; `normpath` instead of `realpath` on the relative side fails 1 (the symlink case I added for it). [R]
- Installed with `.new` then `mv` in W `scripts/` and in `build/m4.6/s3/audit-c3/scripts/` (same two hunks only; audit-c3's V2 differences untouched). Mode bits kept.

## Runs
- `python3 scripts/test_run_tests.py SameFileTests CompareTests CompareDiagsTests EvaluateDiagsTests VprDirectoryTests HelperHeaderTests RealHelperHeaderTests ExpectDiagHeaderTests RefusedHeaderTests SystemHeaderMacroTests`: 79 tests OK in W and in audit-c3. [R]
- `python3 scripts/run_tests.py --check-headers`: 9956 of 9956 headers ok, 0 orphan golden files, 1 skipped. [R]
- Not run: the full `test_run_tests.py` (not asked).
- `ps` after the runs: no run_tests/cerastes/java/z3 left; I started nothing in the background.

Note: audit-c3's `run_tests.py` is its own file (ROOT = audit-c3), so there the relative header path would resolve under audit-c3, as intended for that tree. Scratch: build/m4.6/s3/test-mutator-17/ (patch.py, ins.txt, logs/).

# test-mutator-x2 report 5: object_identity.py's TU-count constants

2026-12-15. [R]. Edited only `scripts/object_identity.py` (lines 89 to 92); nothing rebuilt; `object_identity.py` itself not run against a revision.

**The constants are 32 entries and 31 files, not 31 and 30.** What they count (`load_tus`, `scripts/object_identity.py:131`): the entries of `build/cmake/compile_commands.json` whose realpath'd file is under `<root>/src/`; the files are the distinct paths among them. Counted two ways: (a) `load_tus('build/cmake/compile_commands.json', <worktree>)` gives 32 entries, 31 distinct files; (b) `find src -name '*.cpp'` gives 31, all of them in the compile commands and none missing; the one duplicate is `src/driver/edg_args.cpp` (cerastes and cerastes-fe targets), as the comment says. compile_commands.json is current (08:52 EST, after `seq_class.cpp` joined `src/backend/CMakeLists.txt`).

**The committed constants (30/29) were already stale at HEAD by one TU**: HEAD has 30 `.cpp` files under `src/` (31 entries), because Commit 5 (4813b112, Part G) added `src/backend/pp_scan.cpp` without touching the constants (`git show 4813b112 --stat` has no object_identity.py). Nothing caught it: check.sh runs only the tool's self-test, not the tool against a revision. So the right edit is +2, from the pp_scan.cpp gap and seq_class.cpp.

Diff:
```
-# The cerastes TUs of build/cmake/compile_commands.json (entries under <root>/src/): 30 entries, 29 files
+# The cerastes TUs of build/cmake/compile_commands.json (entries under <root>/src/): 32 entries, 31 files
-EXPECTED_TU_ENTRIES = 30
-EXPECTED_TU_FILES = 29
+EXPECTED_TU_ENTRIES = 32
+EXPECTED_TU_FILES = 31
```
`python3 scripts/test_object_identity.py`: `Ran 45 tests in 3.405s`, `OK`. (The self-test does not read these constants; nothing in it mentions them.)

For the orchestrator (not mine to edit): `internal/notes/process.md:211-212` quotes "30" and "29"; update to 32 and 31 with this commit.

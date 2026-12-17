# test-mutator-sys report 4: forall_not_memcmp_like_no_stop.c moved to tests/long/

Outcome: moved and passing in both modes; `--check-headers` ok. Only this one file changed (renamed). No process left.

1. Layout: `tests/long/memory/negative/` holds long negatives (e.g. merge_sort_array_flip.c, `// timeout:` after the Pins line); followed.
2. `git mv tests/memory/negative/forall_not_memcmp_like_no_stop.c tests/long/memory/negative/forall_not_memcmp_like_no_stop.c` (staged rename, `RM`). The `// twin: tests/memory/forall_not_memcmp_like.c` path is unchanged and still valid.
3. Edits: added `// timeout: 900` (header line 3) and the requested sentence at the end of the Pre-registered line. The expect line `error invariant-preserved @ L28` is untouched.
   The new header line moved the code down one line, so the `<- here` invariant would have been at L29; to keep the expect line at L28 I removed the blank line after the two `#include`s (line 9) and said so at the end of the Pre-registered line. Line 28 is the `CERASTES_INVARIANT` line [R, `sed -n 28p`].
4. Paths naming the old location: `grep -rn forall_not_memcmp_like_no_stop tests scripts doc internal .claude/plans` finds only prose in `tests/memory/negative/forall_not_loop_allsame_always_false.c:4` ("... is pinned by forall_not_memcmp_like_no_stop.c, 26 s"), a bare file name and no path: left as is (not my file). No hit in scripts/, doc/ or internal/.
5. `python3 scripts/run_tests.py --long tests/long/memory/negative/forall_not_memcmp_like_no_stop.c`: PASS [c23], PASS [c++20]; 2 passed, 0 failed; 36 s wall.
6. `python3 scripts/run_tests.py --check-headers`: 9990 of 9990 headers ok, 0 orphan goldens, 1 skipped.

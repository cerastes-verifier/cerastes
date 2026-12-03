# edg-backend report 9 (instance 4): Task 9
(1) `git diff --quiet refs/tmp/e2-edg30 -- src/backend/encode.cpp` held; `git diff 315cbae4 refs/tmp/e2-edg30 -- src/backend/encode.cpp` equals internal/pending/m4.5e2/s2/partC/encoder-half-e2-edg30.patch byte for byte (cmp).
(2) `git checkout 315cbae4 -- src/backend/encode.cpp` (HEAD is 315cbae4); `git diff --quiet 315cbae4 -- src/` holds; git status of src/ empty.
(3) `flock build/m4.5e2/build.lock cmake --build build/cmake`: rc 0 (7 s). md5 build/cerastes: 00d44878cfec8323cf1fc4ab3c775ee5.
(4) `build/cerastes verify doc/modules/ROOT/examples/memory/range_struct_past_end_error.c`: exit 1, one line: "doc/modules/ROOT/examples/memory/range_struct_past_end_error.c:21: error: permission: passes `&p[n]`, which may point outside the structures this function holds".
(5) build/m4.5e2/edg-backend-state.md has the handoff section (encoder half's refs and patch, unaudited and off the branch, reports 2/3/5, lane leftovers, the pre-Flips-X baseline). Nothing run on the box.

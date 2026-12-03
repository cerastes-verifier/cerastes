# il-analyst report 4 (instance 4): sub-step X2, audit round X note 7

**Result: done. Snapshot refs/tmp/e2-il26 (9d50c6fe7fbd7b58b91cdaa2c033a79f0390ed26), parent refs/tmp/e2-il25, one path: src/viper/selftest.cpp (+4 -2). src/vir/lower.cpp is byte-identical to e2-il25's (ran `git diff --quiet refs/tmp/e2-il25 -- src/vir/lower.cpp`: identical, before and after). The worktree's src/backend/encode.cpp was not in the snapshot (path-limited).**

## The diff (build/m4.5e2/il/x2.diff)
```
 bool is_struct_pointer_row(const MapRow& r)
 {
-    return r.category == "permission" &&
-           r.msg.find(", which may point outside the structures this function holds") != std::string::npos;
+    // the row's two messages are `passes <pointer>, which may ...` and `returns <pointer>, which may ...`: the key is the whole shape, so a later row that only holds the phrase is counted
+    static const std::string tail {", which may point outside the structures this function holds"};
+    return r.category == "permission" && (r.msg.rfind("passes ", 0U) == 0U || r.msg.rfind("returns ", 0U) == 0U) &&
+           r.msg.size() >= tail.size() && r.msg.compare(r.msg.size() - tail.size(), tail.size(), tail) == 0;
 }
```
The two message sites in lower.cpp (read: `"passes " + ... + ", which may point outside the structures this function holds"` in `struct_pointer_rows`, `"returns " + ... + same tail` in `ret`) both match the key. The row stays a plain conjunction (note 9).

## Proof
(a) ran: `flock build/m4.5e2/build.lock cmake --build build/cmake` rc=0 (it compiled selftest.cpp and linked cerastes-vir-selftest; the other agent's encode.cpp was already built); `scripts/format.sh --check`: "98 files conform".
(b) ran in lane il (shipped e2-il26, `build --fast` 52 s; `git status --short` empty, HEAD 9d50c6fe): `cerastes-vir-selftest: 3738 lowering cases written to build/e2il/x4, 641 rejection cases checked, 0 problems`: the same two counts as e2-il25.
(d) ran: `diff -rq build/e2il/x3 build/e2il/x4`: no output, "IDENTICAL"; 7476 files in each.
(e) ran, one mutation: in the lane, the START test inverted (`!(r.msg.rfind("passes ", 0U) == 0U || r.msg.rfind("returns ", 0U) == 0U)`), rebuilt, self-test: **17 problems** (`rc=1`), all older cases, none e2x: e.g. `marr_alias_trap: expected 25 check(s) of category permission at line 60 in the position map, found 26`, `marr_two_leaves_alias` (22 vs 24), `e1e2c1_call_owns_needed_reads_held_fail` (12 vs 13), and the e1e2c1_call_local_array_too_long, e1e2c1_owning_caller_too_long, e1e2c1_owning_forward_one_more, e1e2c2_member_*, e1e2d_partnerless_array_member_returns_null families. (Output kept only in this report; the lane's x4m directory removed.) Restored by re-shipping e2-il26 and rebuilding: 0 problems, 3738/641, output `diff -rq` against x3 identical; lane `git status --short` empty, HEAD 9d50c6fe.
(c) does not apply: no case's Viper changes, nothing run through Silicon.

## Snapshot table row
| refs/tmp/e2-il26 | parent e2-il25; src/viper/selftest.cpp only (+4 -2) | X2: `is_struct_pointer_row` keyed on category + "passes "/"returns " start + the tail's end | ok / "98 files conform" | 3738 lowering, 641 rejection, 0 problems | n/a | output byte-identical to e2-il25's x3 | START inverted: 17 problems (older cases) |

Also: build/m4.5e2/il-analyst-state.md updated (Part X's names e2-il20 to il26, what was left unread, the stale comment for Part C's first sub-step with note 10, where S52's findings are). Lane il is at e2-il26, clean. Not run: any Silicon or run_tests run. Token count: not known.

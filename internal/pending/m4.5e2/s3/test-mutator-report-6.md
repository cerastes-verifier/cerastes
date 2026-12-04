# test-mutator report 6 (session 3 of M4.5e2, Task 7: loops and markers over a range at an offset; desk work), 2026-12-04, instance 6

Worktree `.claude/worktrees/m4.5e2-s3`. Nothing in tests/, doc/, src/ or scripts/ touched (the doc pages that `git status` shows modified were modified before this instance); nothing committed; no background job; nothing run through the verifier; no scratch file left (my `build/m4.5e2/tmp/scratch6` was deleted). All work is in the staged copies under `build/m4.5e2/partC-tests/memory/` and `.../memory/negative/`. Read: the state file, report 5, record 0065 item 8 (lines 371 to 425), the existing zero-offset pins `range_loop_fill.c`, `range_loop_search.c`, `range_loop_element_clauses.c`, `range_marker_must_init.c`, `range_marker_ref_to_uninit.c` and their twins, and the set's `ptr_spec_range_offset_get_set.c`, `_var.c`, `_write_wrong.c`, `_caller_short_wrong.c`, `_read_below_wrong.c`. All rows were registered from the record and the zero-offset precedents before any run (no run is possible: the lowering's loop and marker consumers are edg-backend's probe next).

All runs are "local" (this workstation), `uptime` 23:16 UTC load average 5.13, 3.24, 2.45:
1. `sh build/m4.5e2/native.sh <the two positives>`: clang and gcc, c23 and c++20, rc=0 for 8 of 8.
2. `python3 build/m4.5e2/check_here.py <the six negatives>`: ok for each (the `@ L` rows equal the `<- here` lines).
3. `python3 scripts/run_tests.py --check-headers` in a scratch copy of the tree (scripts, tests, include, doc examples, src/backend/*.def) with the whole staged set overlaid: the first attempt stopped with "CERASTES_EDG_GEN not set; run scripts/bootstrap.sh first" (rc=2, my shell had not sourced `build/env.sh`); after `. build/env.sh`: **7112 of 7112 headers ok, 0 orphan golden files, 1 skipped** (7104 before + 8 new), run again after the last edit. The scratch copy was deleted.

## Files (8 new; each twin names its positive; `mode: c23, c++20` everywhere)

### ptr_spec_range_offset_loop.c (`verified`, `native-ok`)
- `fill_from(int *p, int k, int n)`: requires `owns_range(p + k, n) && 0 <= k && k <= 1000 && 0 <= n && n <= 1000`, ensures `owns_range(p + k, n)`; the loop (`INVARIANT(0 <= i && i <= n)`, `DECREASES(n - i)`) writes `p[k + i] = i`. Bounds on k and n are stated so that `k + i` cannot overflow.
- `use_fill()`: ensures `r == 7`; `int a[4] = {7, 0, 0, 0}; fill_from(a, 1, 3); return a[0];` (a[0] is outside the lent range [1, 4): framed through the call).
- `search_from_one(const int *p, int n, int x)`: requires `reads_range(p + 1, n) && 0 <= n && n <= 1000`; ensures `r, reads_range(p + 1, n) && (r == -1 || (1 <= r && r <= n && p[r] == x))`; `int i = 1;` invariant `1 <= i && i <= n + 1 && (i == 1 || p[i - 1] != x)`, decreases `n + 1 - i`, `while (i <= n)` returning `i` when `p[i] == x`, else `-1`.
- `use_search()`: ensures `r == -1 || (1 <= r && r <= 3)`; `int a[4] = {5, 6, 7, 8}; return search_from_one(a, 3, 8);`.
- No quantifier (the quantifier's `p + k` argument is item 10's, not built for loops).
- UNSURE (all fail closed if wrong): (1) the first run of a loop place with a SYMBOLIC offset (S52 (a) verified a loop place at a constant one); (2) the local-array callers of an offset callee, the `{7, 0, 0, 0}` initializer, `r == 7` through the call and `int a[4]` to `const int *` (report 5's question C: no probe has a local array calling an offset callee); (3) the invariant element read `p[i - 1]` at offset 1.

### negative/ptr_spec_range_offset_loop_below_wrong.c
Row: `error permission @ L14`. `fill_below` is `fill_from` with `1 <= k` stated (room below, so no bound row joins) and the store `p[k + i - 1] = i;  // <- here`: at i == 0 it writes `p[k - 1]`, below [k, k + n). One permission at the store. Mutation note (corrected after the advisor's read): a mutation that drops the offset from the place's LOWER bound only makes the place [0, k + n), which covers every `p[k + i - 1]` (this test would verify); the positive's `fill_from` catches both bounds losing the offset. UNSURE: one error or more (an `out-of-bounds` may join if the bound row does not see the room `1 <= k` gives); the message wording.

### negative/ptr_spec_range_offset_loop_invariant_wrong.c
Row: `error permission @ L13`. `search_below` over `reads_range(p + 1, n)` with invariant `1 <= i && i <= n + 1 && p[0] >= 0` on the line that also holds the `while` (`// <- here`): the invariant reads `p[0]`, just below the place. Same shape as `range_loop_invariant_element_unframed.c` (`p[1] >= 0` with no atom: ONE permission at the invariant line, nothing else; the failed permission row's assumption ends the path). I first wrote a tautology `p[0] == p[0]` and replaced it on the advisor's word (a visible self-comparison might be rejected by the `-Wall` shape rules, which would make the twin `rejected`). UNSURE: one error (the entry and back-edge rows of one atom with one text print once) or two rows at L13.

### negative/ptr_spec_range_offset_loop_high_wrong.c
Rows: `error out-of-bounds @ L15`, `error permission @ L15` (in that order, as `range_loop_fill_high.c`). `fill_high` is `fill_from` with `while (i <= n)`: `p[k + n]` is one past [k, k + n) and the shape line only says the block covers [offset_of(p), offset_of(p) + k + n). UNSURE: whether the bound row fails at the offset (else a single permission).

### ptr_spec_range_offset_markers.c (`verified`, `native-ok`)
- `fill3_at_one(int *p CERASTES_MUST_INIT)`: requires `owns_range(p + 1, 3)`, ensures `owns_range(p + 1, 3) && p[1] == 1`; stores `p[1] = 1; p[2] = 2; p[3] = 3;` (straight-line, constant count: a loop filler needs C4's quantified invariant over an offset base).
- `use_fill()`: ensures `r == 1`; `CERASTES_UNINIT int a[4]; fill3_at_one(a); return a[1] + (a[3] - a[3]);`.
- `wr_at_one(int *p CERASTES_REF_TO_UNINIT)`: requires and ensures `owns_range(p + 1, 3)`; `p[2] = 7;`.
- `use_ref()`: ensures `r == 1`; `int a[4] = {1, 2, 3, 4}; wr_at_one(a); return a[0] + (a[3] - a[3]);` (a[0] outside the lent range keeps value and flag; a[3] inside keeps its flag).
- UNSURE: the marker rows at a non-zero offset (the filler's flags of [1, 4) and the caller's call rows marking a[1..3]: the lowering's first marker consumer at an offset); `x + (y - y)` as in `range_marker_must_init.c`.

### negative/ptr_spec_range_offset_markers_partial_wrong.c
Row: `error postcondition @ L14` (the closing brace of `fill3_at_one`, which writes p[1] and p[2] only). The caller is the positive's. UNSURE: the text names the first element not initialized; one error, not one per element.

### negative/ptr_spec_range_offset_markers_read_below_wrong.c
Row: `error uninitialized @ L21`: the caller passes `CERASTES_UNINIT int a[4]` to the filler and returns `a[0]` (below the offset range, never promised). If the call's marker rows lost the offset they would mark [0, 3) and the read would verify. UNSURE: nothing beyond the first run of markers at an offset.

### negative/ptr_spec_range_offset_markers_ref_read_first_wrong.c
Row: `error uninitialized @ L12`: `wr_at_one` does `int x = p[1];  // <- here` before writing `p[1]`; the caller is the positive's.

## Registered rows
| file | rows | status |
|---|---|---|
| ptr_spec_range_offset_loop.c | verified, native-ok | not run |
| ptr_spec_range_offset_markers.c | verified, native-ok | not run |
| negative/..._loop_below_wrong.c | permission @ L14 | not run |
| negative/..._loop_invariant_wrong.c | permission @ L13 | not run |
| negative/..._loop_high_wrong.c | out-of-bounds @ L15, permission @ L15 | not run |
| negative/..._markers_partial_wrong.c | postcondition @ L14 | not run |
| negative/..._markers_read_below_wrong.c | uninitialized @ L21 | not run |
| negative/..._markers_ref_read_first_wrong.c | uninitialized @ L12 | not run |

## The count against the cap of 44
The cap of 44 is the size of report 1's proposed set (Task 2); every later addition (the restored twins of report 3, the corrections of report 4) already sits on top of it, and the set held 74 files after report 4. With these 8 the set is **82 files** (23 positives, 59 negatives under `memory{,/negative}/`), plus 6 doc examples and 4 re-pointed pin copies: 38 over the cap of 44, as 30 were before. The 8 are on top for invariant 2 (an encoding rule needs a must-verify test and a must-fail twin from C): the loops and markers over a range at an offset had none in the staged set.

## For the next instance
The copy step (state file, "Task 6 (instance 5)", step 2) now moves 82 files, not 74; the timed run's list picks them up unchanged. The state file's "Task 7 (instance 6)" section lists the new first-run unknowns. Report 5's questions A to D stay open.

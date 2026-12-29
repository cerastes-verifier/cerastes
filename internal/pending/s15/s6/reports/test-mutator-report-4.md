test-mutator-4: items 1 to 3 done. 20 new tests; with the edited `loop_store` and one existing test, 22 files pass `run_tests.py` on frozen e2 (62 passed, 0 failed); `--check-headers` 16587 of 16587 ok. Commit 10 can be cut. One lint finding below (predates the session, does not block).

B1 (e), measured first: `keep(&s.stock[1])` on a structure local gives `lifetime` at the return in c23 and c++20. As expected; no finding.

New tests (all under W/tests/memory/; negatives in negative/; names start const_mem_arr_):
- (a) global_owns_store, gstruct_owns_store, gmember_owns_store: `permission` under owns(g), owns(gs), owns(gs.stock). Positives global_owns, gmember_owns.
- (b) loop_range_store, loop_member_store, loop_pointee_store: `permission`. Positive loop_places. `loop_store`'s Pins line now says "a local array".
- (c) reject_goto, reject_case (C only; reject_case lists frontend-warning var_with_uninitialized_field).
- (d) reject_elem_matrix, reject_elem_fnptr_array, reject_elem_struct_array: `unsupported_declaration`, one diagnostic each (global arrays; a local one adds "element ... not accepted" diagnostics).
- (e) member_keep: `lifetime`.
- (f) const_local_lend: `permission`; heap_one (positive, C only) and heap_one_stale: `check`.
- Item 2: forall_old (positive) and forall_old_wrong (`check`: keeps every id but the sold one's).

Deviation from hp01 in (f): the counsel program's `check` sits after a loop that writes `id`, so it fails whatever the lend does. heap_one_stale is straight-line: the positive claims id == 1 after the lend, writes 5 through a cast, claims 5, frees; the twin claims 1 after the write.

Viper lint on the new tests' output (frozen e2, W's lint): 32 files clean.
FINDING (fail closed, not from this session): the lint refuses a unit that has a global array of structures and another structure's `alloc_struct_*` but no alloc of the element type ("its type witness entry names `struct_0_item`, which no `alloc_struct_0_item` method of the file declares", decision 0064 item 17). My first global_owns positive (g beside a global `struct shelf`) got 12 such lines. A copy without `const`, built by the base binary and read by the HEAD lint, is refused too. I split the positive into two files, so the tree does not hit it. Program and outputs: S/test-mutator/lintfind/ (src/noconst.c, noconst.base.vpr). A user never runs the lint, but check.sh would fail on such a test: a row for the lint's owner or the plan's owed list.

Not run: the mutation lane (waits for resume), viper_mutate, check.sh. No harness or script edits this round.
Commands: S/test-mutator/rt.py env-e2.sh -j 3 over S/test-mutator/b1.lst (log b1-final.log).

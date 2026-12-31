# test-mutator-T5: F5 tests (0087 item 4), on frozen f5a
**47 tests + the doc example are written and each passes on f5a in both modes with its current text.** No wrong program verified. No existing test edited. `git add -N` done. Names: `owning_field_loop_taken_<n>.c`; list: S/test-mutator-T5/list.txt; all written by S/test-mutator-T5/gen.py.
Doc example `doc/modules/ROOT/examples/memory/owning_field_loop_taken.c`: verified, both modes, native-ok, 49 s; check_doc_examples OK. f5_pos is `.._replace.c`.
Also: --check-headers 16676 ok; run_contracts --sweep levels 1, 2: 13 programs, all `same` (it skips the doc example: no main).

Times: s for both modes together; L = clang4 lane under load ~100+, else here under load 25-55. L@n = line; every outcome equals the expect in both modes.
**Verified (13):** calloc_malloc 143L, data 139 (f5_pos_data), do 46L, for 157L, goto 77L, goto_other 122L, held 90L, nested_short 221L, peer 68, replace 184L, second_short 99; long (timeout 600): nested 308, second 318.
**Must fail:** calloc_malloc_uninit uninit@36 138L; dfree invalid-free@32 213L; dfree_owner invalid-free@31 91L; do_dfree invalid-free@37+leak@41 67L; do_uaf lifetime@44+leak@52 118L; for_leak leak@37 105; goto_dfree invalid-free@35 75L; goto_leak leak@53 120L; held_leak leak@48 204L; held_uaf permission@43 83L; leak_alias leak@29 96L; leak_data leak@38 120; nested_short_dfree invalid-free@40 208L; peer_dangling permission@35 87L; peer_leak leak@40 94; second_short_uaf permission@44 82; stale uninit@40+check@41 186L; uaf permission@31 92L; uaf_data lifetime@28 169L; long: nested_dfree invalid-free@34 249; second_leak leak@45 185.
**Right, refused:** do_false_alarm leak@39 65L; unwritten_false_alarm uninit@36 156L; second_false_alarm (long, 361) 11 rows.
**Refusals** (local, seconds each; 18 runs pass): reject_{local_not_owning, member_not_owning, member_with_owning, nested, owner, owns_member, owns_star, parameter, two_loads} unsup at the clause; reject_alias permission@23.

## Expectations corrected after a first run
- do_dfree, do_false_alarm: leak at `return` ("owning `v` still holds its block"), not the closing brace. goto_leak, do_uaf stay at the brace.
- leak_alias: at the `*pv = ..` line ("assigning to owning `v` .."), not the loop's brace.
- second_false_alarm: derived 2 invalid-free + leak; pinned the 11 rows (3+1 uninit per free of aux, free(v) too).
- Program fixes, warnings only: unused `pv`, `pz`, `c`, `y` now have real uses.
## Departures from the briefing
- dfree, leak_data are the f5d forms (data set before the loop): natively wrong.
- held_uaf frees `data` after the loop and second_leak drops the after-loop `free(aux)`: one error each.
- A second-member short test with a free in the loop took ~190 s a mode: now it writes through `aux`.
- "60 s" read per mode. data and leak_data were 60-70 s a mode under load (il-analyst, quieter: 26-29).
- do's twin is a new positive (free after the loop), also the workaround do_false_alarm names.

## Open
- reject_two_loads: the text says cerastes adds the atom `v->next->data` itself, but the user wrote it (fail-closed, wrong wording).
- Rerun after a repair: `gen.py`, re-append the doc line to list.txt; lane_tests with a new RUN=. reject_* must run here (the lane tree has no src/diagnostics.def). local.sh <log> <tests> runs them one at a time.

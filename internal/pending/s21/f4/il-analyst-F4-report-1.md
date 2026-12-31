# il-analyst-F4, report 1: F4 (record 0087 item 3) cut out alone

## Outcome
Done. Item 3 stands alone on Commit 1 (6ae35522f3): snapshot refs/tmp/s21-s1-f4 = c0e290ea74, worktree S/f4-wt, frozen S/frozen/f4.
It needs no piece of items 1 or 2. Self-test 0 problems; 12 tests x 2 modes all give exactly their expect lines; format.sh --check
conforms (192 files); --check-headers: 16628 of 16628 ok, 0 orphan goldens, 1 directory skipped (verifast). Nothing committed.

**For you before the commit (not mine to edit):** f4 holds src and tests only. The docs of p6 are all in the remainder patch,
item 3's among them: memory.adoc (Commit 1's text still says the copy of a structure with an integer member is reported as
`uninitialized`, false with f4; p6's replacement sentence is about `s = make();`, but its other new sentences are item 2's),
encoding.md "What a fill flag starts with", record 0087/0056 and the notes (invariant 8).

## Why the source diff is item 3 and nothing else
`git diff 6ae35522f3 refs/tmp/s21-s1-f4 --stat`: 16 files, +659 -52; src: lower.cpp +58 -13, selftest.cpp +2, selftest_cases123.inc +109.
lower.cpp has four hunks: (1) the new `fill_flag_starts` and `loop_calls_give_values` (the route through a callee, 2301); (2), (3)
in `flags_kept_entry`, the `wef_` and the `wea_` start both call `fill_flag_starts`; (4) `stores_type` gains `through_pointer`, plus the
new `names_an_object`. The four functions are byte identical in p2 (9abb4e5424) and p6 (ec308321c7), so item 3 has not changed
since p2. No change of `site_pointer_written`, places, ghosts or site order. Self-test: only `Lflag`, `lown_flag_program` and the
five `lown_flag_*` cases (identical in p2 and p6), a header comment cut to item 3, `define_loop_owners()` with those cases alone,
and the include and call in selftest.cpp.

## Tests (S/f4-list.txt: 11 new, 1 changed; the removed pin in S/f4-list-removed.txt)
Changed: negative/owning_field_loop_struct_copy_unwritten.c, its `Pins:` comment only (it names the moved pin). Not taken:
`field_flag*` and `callee_fills_member*` (item 2 by their headers). F3's two pins are untouched.

## Runs (here, on frozen f4, -j 2 through memrun; `*` = owning_field_loop_)
`CERASTES_TIME_SCALE=1 MEM_ONE=12G memrun python3 -I S/il-analyst-F4/rtt.py S/f4-wt -j 2 <S/f4-list.txt>` (rtt.py = f4's
run_tests.py that prints every time): 48 passed, 0 failed, clang 10 and GCC 10 native-ok runs (log S/il-analyst-F4/runs-timed.log; a
first run without times, runs.log, gave the same 48). Every row's outcome is the file's expect line, met in both modes.

| file (under tests/memory/) | outcome | c23 s | c++20 s |
|---|---|---|---|
| *copy_of_given.c | verified | 7.8 | 8.0 |
| *flag_callee_fills.c | verified | 5.4 | 6.2 |
| *flag_given_copy.c | verified | 7.7 | 7.9 |
| *given_unread.c | verified | 8.0 | 7.9 |
| *struct_copy_int.c | verified | 6.7 | 7.7 |
| negative/*copy_of_given_double_free.c | error invalid-free @ L44 | 7.6 | 7.6 |
| negative/*flag_callee_fills_nothing.c | error uninitialized @ L36 | 6.3 | 5.8 |
| negative/*flag_given_copy_stored.c | error uninitialized @ L42 | 10.6 | 10.7 |
| negative/*given_read_false_alarm.c | error uninitialized @ L39 | 6.0 | 6.1 |
| negative/*given_unread_read.c | error uninitialized @ L41 | 8.0 | 7.9 |
| negative/*struct_copy_int_read.c | error uninitialized @ L37 | 7.5 | 8.0 |
| negative/*struct_copy_unwritten.c | error uninitialized @ L36 | 6.3 | 5.7 |

Self-test: `memrun S/frozen/f4/cerastes-vir-selftest <dir>`: 6232 lowering, 2012 rejection cases, 0 problems.

## The rest
S/f3-parked/f3-on-f4.patch = `git diff --binary refs/tmp/s21-s1-f4 ec308321c7` (all paths, src, tests, doc, internal). Applied to
f4 in a temporary index it gives tree 7e422e05f56e, the tree of ec308321c7: byte for byte.

## Not run
Corpus regeneration and refusals (yours); no lane run; no check.sh, no full run_tests; no run of the new tests on Commit 1 (so
which of them would fail without f4 is not measured here); counsel not called.

## Left standing
S/f4src (its working tree = the f4 content; take the commit from the ref) and S/f4-wt (the frozen binaries have its include/
compiled in). W itself untouched (its uncommitted changes as before). Seen in W, not mine: an untracked directory `--help/`
holding .vpr files.

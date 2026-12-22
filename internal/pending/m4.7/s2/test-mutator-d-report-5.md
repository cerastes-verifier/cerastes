# test-mutator-d report 5 (M4.7 session 2): the x3 run (07:3xZ 22 Dec)

## Outcome
[R] x3 (`0205e252`, `-v -j 2`, `test-mutator-d/run-x3.log`, `run-x3.files`): 199 files, **722 passed, 8 failed (4 files)**.
**No wrong program verified.** Two of the failures are exit 3 (a time-out), in a test of mine whose program times out on
Commit 1 too; both pairs are corrected and pass singly on x3 (`recheck-x3.py`, frozen x3, warnings counted, 0
differences). No expected category changed. Commit 1's `fnptr_*` not run, as you said.

## The 4 failing files
1. `leaf_kinds.c` (+ `_checked`): a true `lifetime` row in `use_ptr` (`*a = NULL; q = where(); q->p = &z;`: `where` may
   have changed `s.p`, so `*a` may dangle). Program fault: `where()` is now called first. Passes singly (both modes).
2. `other_outputs_not_handed_out.c` (+ `_checked`): **no verdict in 300 s**, both modes. [R] the same file on
   `frozen/c1` also gets none in 300 s (load 4 to 7): older than Part X, four declared-only outputs in one function
   (two, one or one verify in 5 to 8 s). Split into `other_outputs_not_handed_out` (`reads` and `live`),
   `member_load_not_handed_out`, `struct_result_not_handed_out`, each with `_checked`; `reject_member_load` and
   `_struct_result` now twin theirs. **For the notes (not this part's):** that limit (`probe3/all.c`, `c1`).

## Added and run singly on x3 (all as written, both modes)
- `consume_wrapped.c` (+ `_use`): the wrapper with a body.
- `loaded_other_type_handed_out.c` (+ `_checked`): q07a.
- The split files above.

## Times
Files over 60 s (both modes): the two timed-out ones (600 s, now split: every new file under 12 s a run) and
`tests/memory/owning_field_cover.c` (79 s, an older test; 58 s on x2). Nothing else.

## Now
Tree: `files.txt` 94 test files of mine (+ the two `old_block_free` corrections); headers 11382 of 11382; `check.sh`
376 compiles, 0 failures.

## The mutation lane: started, stopped, not run
I stopped it after 100 s (15 mutants, `mutate.jsonl`) so that this report reaches you: a hand-back ends my run, and no
process may outlive it. Its inputs are ready: `test-mutator-d/mut.files` (98 `error` tests of Part X) and
`test-mutator-d/vpr/` (from `x3/vpr`, plus the six files changed since the x3 tree, regenerated with the x3 hook). **Resume
me to run it** (`--jobs 2 --new-vs $S/base/vpr --owed mutate-owed.md`): 1059 mutants, about 6 s each at two jobs, so
about 105 minutes [I from the first 15]; `--max-per-class 2` is 273 mutants (about 27 minutes), `--max-per-class 1` 146 (about 15) [R counts].

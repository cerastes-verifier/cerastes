# test-mutator report 2 (S11 session 1, phase 1b)

## Outcome
Both pairs are written, pre-registered and run once on the frozen base. No `expect:` line changed after a run. Without the array,
all four behave exactly as their `expect:` lines say, so both shapes are correct programs. No decision needed. [R]
`W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11`.

| File (under `W/tests/memory/`) | Expect | Frozen base, both modes | Without the array (c23) |
|---|---|---|---|
| `heap_array_loop_owner_handoff_read.c` | verified, native-ok | `uninitialized @ L24` | verified |
| `negative/heap_array_loop_owner_handoff_read_uninit.c` | `uninitialized @ L23` | the same (PASS) | the same |
| `heap_array_loop_cell_written_site.c` | verified, native-ok | `permission @ L30` (the store) | verified |
| `negative/heap_array_loop_cell_written_site_wrong.c` | `check @ L34` | `permission @ L30` | `check @ L34` |

- The handoff twin passes on the base, so it is no evidence for the new lines by itself. It guards against a flag clause that
  ignores the entry flag.
- Neither must-fail twin exercises the written site's separation rows (line kind 5): a mutant that drops such a row would
  still be caught only if the mutation lane finds another outcome. The lane after Commit 1 will show whether it survives [I].
- Pre-registration appended to `W/build/s11/s1/test-mutator/prereg.md`; logs `before-1b.log`, `oracle-1b.log` there.
- Runs: 8 on the tests and 4 oracle probes, one at a time. No process of mine is running.

## The second judge of the read chains (the lint-owner's twin)
`W/tests/memory/negative/heap_array_loop_cell_invariant_about_zero.c`, twin of `heap_array_loop_cell_unwritten.c`: `invariant-entry @ L25`.
Pre-registered in `prereg.md`. Frozen base, both modes: `permission @ L25` (the clause reads `*r`, which the loop does not hold);
without the array (c23): `invariant-entry @ L25`, as expected. [R]
- **One program change after its first run**: the front end warned that `r` was set and never used (a failure in the harness; `(void)r`
  did not silence it in c++20), so `r` is now compared with `NULL` after the loop. The `expect:` line and its line number are
  unchanged; the header says so. The lint-owner's scratch copy does not have this change.

## T-C's two pairs
In `W/tests/memory/` (and `negative/`), pre-registered in `prereg.md`, both modes, run once on the frozen base: all 4 files in both modes as
their `expect:` lines say (20 of 20 with native-ok; `before-tc.log`) [R].
- `heap_array_loop_range_maybe_null.c` (verified) and `..._wrong.c` (`check @ L27`).
- `heap_array_share_given_no_loop.c` (verified) and `negative/heap_array_loop_share_given_false_alarm.c` (`permission @ L24`, the false
  alarm, home M8; `internal/notes/m8.md` is not edited by me).
- Change from T-C's programs: the two share programs drop the unused `int *a` parameter (native-ok would fail on it).

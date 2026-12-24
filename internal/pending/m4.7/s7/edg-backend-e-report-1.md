# edg-backend-e report 1 (M4.7 s7, Part B2: the refusal's text, encoding.md, one self-test case)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Claims are [R] unless marked [I].

**Outcome: done. Only refusal texts change; no verdict, tag or line changed in anything compared, and the corpus Viper and map files are byte-identical to the base.** No decision is needed.

## Patch
`$S/part-b2-fix.patch`, against `refs/tmp/m4.7-s7-b2` (`git apply --cached --check` passes): `src/backend/encode.cpp`, `src/viper/selftest_cases96.inc`, `internal/encoding.md`.

1. **The text** (`predicate_loop_ok`): `places` now also holds every parameter whose `requires` has the pair (`vir::requires_place_pair_atom`), with or without an instance in the loop. Its `owns(*n)` and `n` as non-holder pass, and `vir::predicate_loop_by_ref` (asked at `settle_predicate_loops_of`; `check.cpp` asks it again [R: code]) refuses the loop.
2. **`encoding.md`, B2 section:** now "as built": the framed case, the named case, the rows before the loop and at the back edge, the invariant, the bare `old(.. pg(p_n.v) ..)` read. Read from the emitted Viper of `pred_place_loop_fill.c` and from `lower.cpp`. The remark that the liveness row would fail without the separation row is the record's (item 23), not run here [I].
3. **Self-test:** `refprej_other_predicate_beside` (`nodes(*n) && marks(cur)` beside `owns(*n)`: "beside the instance over `*n`, other than one more instance of the same predicate").

## Which programs change their text
The new text: `... and names the parameter 'n', whose list is held by reference, without an instance over `*n` in its invariant (write `cerastes_owns(*n) && nodes(*n)` there) (record 0076 item 23: M8)`.

Of 759 runs (the B2 drafts, `b2t-wt`'s untracked drafts, the auditor's probes; both modes; no Silicon) 14 outputs differ, 0 in exit status, tag or line: `pred_place_loop_reject_name_no_atom`, `..._owns_no_instance` (each in both draft copies), `d11`, `k10`, and the auditor's `e35_read_other_framed` (the same form over `*m`).

**Wider than "the new phrase"**, seen in my own probes (`$S/edg-backend-e/probes/`, same tag and line, each rejected as before): a loop that names `n` without the pair and also has another reason to be refused now shows that reason instead of `uses the pointer variable "n"`:

| Probe | New text |
|---|---|
| `y_other_nonholder` | `uses the pointer variable "h"` (another non-holder) |
| `y_assigned` | `names the parameter 'n', which the function assigns or takes the address of` |
| `y_int_cell` | `in a function with the cell variable "c"` |
| `y_owner_local` | `in a function with the `owning` variable "o"` |

Unchanged, as they should be: a guarded `owns(*n)`, `reads(*n)`, `live(n)`, `owns` with `reads` (still "holds a permission or block atom"); a lone or unpaired `owns` in the `requires`; `owns(*n)` twice or after the instance. None of the probes moved from rejected to accepted.

## Proof
- **Self-test** (new binary): **5240 lowering cases, 1623 rejections, 0 problems** (b2: 5240, 1622). The written files are byte-identical to `frozen/b2`'s self-test.
- **Regeneration** against `$S/base/vpr`, 12 jobs, whole corpus: 15534 of 15534 written; 31070 files in both, only `.regen.lock` and `MANIFEST` differ (`proof/cmpvpr.log`).
- **`rejections.py`** (5880 runs, 8330 lines): the new binary's list is identical to `frozen/b2`'s (`cmp`). Both exit 1 on the same 8 header mismatches, the four approved flips in both modes.
- **`rejtexts.py`**: 5880 texts each side, 0 differ (paths and the command line normalized; `cmptexts.py`).
- The old side ran from `b2-wt` (`proof2.sh`, `steps2.txt`). The first old-side try from my tree failed on the frozen binary's compiled-in vlibc fixture path and my own wrapper; its outputs are not used. Nothing was written in `b2-wt`.
- Pinned clang-format over the two C++ files: clean. `run_tests.py`, `check.sh`, the lint and Silicon: **not run** (no verdict path changed).

## Housekeeping
No process of mine is left. `$S/b2f-dev` (my dev worktree, 833 MB of build) can be removed: `git -C <W> worktree remove --force $S/b2f-dev`. Large scratch in `$S/edg-backend-e/` is deleted; scripts, probes and logs remain (1.7 MB).

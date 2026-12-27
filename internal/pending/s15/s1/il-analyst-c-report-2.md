# il-analyst-c, report 2 (S15 session 1, 2026-12-25): Audit L's B1 repaired, the `frozen_type` backstop

## Outcome
Both done. [R] `audit-l/p/alias6.c` and `alias7.c` verify in c23 and c++20 (`alias6n.c`, `alias7n.c` still do); `amt4.c` has only the base's `lifetime` error. Self-test 5447 lowering + 1712 rejection cases, 0 problems;
the 10,734 `base/st` files and il-analyst-l-b's 94 `cof_*` files byte-identical; Silicon 33/33 (8 `cof_moved_*`, 25 `cof_owned_*`); `lint_viper.py` clean on all 80 `cof_*` files and on 32 probe files; format clean.
NOT run: `run_tests.py`, `run_selftests.py`, any regeneration.
**Lint:** no rule needs a change. The one rule that reads `written_checks`' rows (`loop_cell`, predicate loops) is over an `owns` atom, whose rows are unchanged.

## B1 repair [R: lower.cpp `written_not_frozen`, new, and `written_checks`]
At the back edge the two amount rows of a `reads` atom (value and flag) are `(c != <frozen cell>) ==> perm(c.f) >= aw`, over the FROZEN LOCAL CELLS among the loop's places of the atom's field
(`pl.cell && frozen_here(pl.var)`). None such: the row's text is today's.
**This is narrower than what you named** (`written_notauto_v`, all automatic places): only a frozen target is let off, so every other target keeps today's check and message.
**Why nothing is lost:** where the guard is false, `c` is a frozen local's cell. There the loop's invariant states no amount of the atom's (`written_notauto_v` is false), only `kv > none` of the place
(a frozen cell is never given away whole: `owns` needs `write`). The cell itself is an automatic place: the invariant states `acc(k.f, kv)` and its back-edge row `perm(k.f) >= kv` is asserted and Silicon proves it.
The rows removed there guarded nothing the invariant exhales, and Silicon still checks the whole invariant itself.
**Liveness row (`written_notauto_l`): not changed.** A frozen cell keeps its liveness cell whole, so `perm(lv) >= al` holds as before.

## Your other questions
| question | answer |
|---|---|
| entry | no change needed: a `reads` entry row asks `perm > none`, which a frozen cell has [R] |
| `break`, `continue` | `written_checks` has two call kinds only, entry and back edge; `continue` lands before the back-edge rows, `break` has none. `break`/`continue` probe verifies [R `b1/break_after.c`] |
| `written_amounts` | unchanged: an entry ON a frozen cell takes `aw = write/2` (frozen -> plain verifies). [I, not probed] such an entry also turns on the "value unchanged while `aw < write`" conjunct, as an entry on a `reads` parameter does; it bites only a move onto a non-automatic writable cell (a minted share) |
| `owns(*c)` | keeps both rows: "ends without owning `*c`" at the back edge, "enters this loop without owning" at the entry [R]. Note: `owns(*c)` moved onto a `const` local VERIFIED at the base (`b1/owns_back.c`); refused now by record items 1 and 3 |
| frozen structure leaf | covered (a leaf place): `b1/sleaf.c` verifies (the base refused the program for the `const` structure) [R] |
| frozen array element | unchanged: arrays are range places, not in the guard. From a plain cell: `permission` at the back edge (base: exit 3); from a frozen scalar: exit 3, as at the base and for non-`const` arrays [R `b1/arr_*.c`; Audit N3] |

## Backstop
`check.cpp` `frozen_type`: a structure leaf that is `owning` or `ref_to_uninit` refuses the type (F3, internal). Cases `cof_rej_owning_leaf`, `cof_rej_marked_leaf`.

## Self-test cases (`selftest_cases105.inc`)
`cof_moved_from_cell` (with the two guarded rows pinned as text), `_from_param`, `_from_frozen`, `_onto_member`, `_lost` (onto a parameter that is only `live`: the value row, with the range and liveness rows),
`_owns`, `_owns_entry`, `_vacuity`.

## For you
1. **A test of test-mutator's is wrong, not my file:** `tests/memory/const_obj_local_loop_reads.c` expects `verified`, but `pointer_cell` fails `lifetime` at line 54 (`return *c == NULL;`) at the BASE binary too
   (the loop keeps no liveness of `**c`; it is `amt4.c`). With `return 0;` on that line the file verifies in both modes with my binary, and the frozen l1 binary still fails it at lines 21, 36, 53
   (`il-analyst-c/b1/loop_reads_fixed.c`). Its twin `..._reads_keep.c` and `..._loop_owns.c` give their expected lines.
2. `unfreeze.py` does not strip the new guard; it can matter only for a program with a frozen local AND a `reads` loop invariant. Of 104 `const`/reads files I emitted, only the two new `..._loop_reads*.c` have it.

## Counsel calls
None. Processes left running: none (at most 2 verifier runs at a time, through `memrun`). I rebuilt `build/cerastes` at 17:10Z (under the lock).

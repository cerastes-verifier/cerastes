# il-analyst-b report 2: 19d built (S16 session 1, lane B, phase 2)

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16, S = W/build/s16/s1, L = S/lane-b, B = S/il-analyst-b.
[R] = read in code or output produced this session; [I] = inferred.

## Outcome

19d is built, proved without the box, and frozen in `S/frozen/b1/` (README). No stop. **V-B holds with fewer files than
listed: 106 programs of 125 and 51 self-test cases of 57; the rest are over-counts of `receiver_count.py`, not misses.**

## Diff (L, uncommitted) [R]

| File | What |
|---|---|
| `src/vir/lower.cpp` | `apart_receivers(pl, o)` after `apart_unless_null`; used at `add_place` and the heap place (+18, -2) |
| `src/viper/selftest_cases78.inc` (new, `git add -N`) | 10 cases `s16b_*`: 5 shapes, each with a vacuity twin |
| `src/viper/selftest.cpp` | the include and `define_s16b_cases()` |

No older case's text pin changed. `VIR_CASES_MIN` not touched (edg-backend: 4838 -> 4848). `memory.adoc` and the test
files in L are other agents'.

The helper is bare where O is a global's address (`!o.heap && key_is_global(o.param)`) or the two places have one root;
otherwise `O != null ==> pl.recv != o.recv` on `o.lroot`, the expression O's own guard tests.

Cases: local beside a null local; parameter beside a null parameter; global beside a null parameter (the test is the whole
guard); local beside a null loaded root; local beside a global (O never null: bare, pinned with an absent check).

## Proofs [R]

| Check | Result |
|---|---|
| build (`-Werror`), `format.sh --check` | 0 warnings; 142 files conform (the new file was run through clang-format: whitespace only) |
| self-test | 4848 lowering cases, 1418 rejection cases, 0 problems |
| self-test Viper vs `S/base/st` (`recvtest_pairs.py`) | 51 changed, 10 new, 0 failing, 0 outside the list; no map changed; 415 lines, 459 conjuncts |
| suite regeneration vs `S/base/vpr` (12,830 files) | 204 files of 106 programs changed, 0 failing, 0 outside the list, no map changed; 2,380 lines (invariant 1,380, assert 762, if 238), 3,714 conjuncts |
| lint, `CERASTES_JOBS=1` | 61 self-test files clean; the 204 changed suite files clean |
| 10 new cases through Silicon | 10 passed |
| the 4 verify cases with a conjunct to strip, test taken out (`B/strip.py`) | all 4 FAIL with the loop's permission row (fail-before control) |
| report 1's probes on b1 | `g1`, `l3` verify (failed on base); `v1`, `v2` verify; `v3`, `v4` fail `check` as on base |
| F1 `tests/memory/heap_loop_null_root_receiver.c` | verified, c23 and c++20 |
| the residual-form programs (8 older than lane B's tests, both modes) and `s11a_beside_array_part{,_vacuity}` | 38 passed, 0 failed (`B/res.log`) |

**Regeneration, one deviation:** run from `S/base-wt`'s scripts (so the test set is the base's; lane B's new tests are
not in it) with b1. 19 `tests/vlibc/negative/string_src_*` files failed there, because the binary reads source fixtures
only under `L/tests/vlibc/negative`; regenerated from L with `--only` (19 of 19) and compared with the rest.

## Why the list is longer than what changed [R: `B/classify_vb.py`]

Every listed conjunct, by O: a root's: 576 tested, 1 bare; a local cell's (`O := alloc_..`): 90 bare, 0 tested.
- The 90 are site 26750 and local-cell places: unchanged by the record. `receiver_count.py`'s "compared with null" filter
  does not keep them out (my report 1 said it would, marked [I]: wrong).
- The one bare root conjunct (`written_struct_two.c` c++20, `v_q__3 != v_t__4`) stands inside a `?:`/invariant term of
  the user's invariant `q != t`, not a place guard [I from the source line; the Viper file is unchanged].
So the 19 unchanged programs and 6 unchanged self-test cases are correct as they are. The record's "125 programs ... 57
self-test cases" should read **106 and 51** at "As built (S16)" (and the residual-form counts may be lower: not recut).

## Not run

- Silicon over the 106 changed programs (both modes, the time rule) and over the **51 changed self-test cases**: more
  than 40 runs, the box's. Inputs: `B/changed-st.txt` (in `B/st/`), `B/changed-vpr.txt` (in `B/vpr/`).
- `rejections.py --base` (no front-end or check change), `build_docs.sh`, `check.sh`, test-mutator-b's new tests.

## For Audit B, attack first

1. **The premise per root kind.** A false premise costs at worst a failed entry check (two `acc` of one cell are proved
   at entry and back edge, never assumed) [I: Viper's loop semantics]; so look for a correct program that now fails, not
   only a wrong one that verifies.
2. **A loaded root under a guard** (`eb_` unconstrained where the load's guard is false), and `lb_` loop-entry snapshots.
3. **A pointer local the loop assigns** (O is the ghost `hb_..`), null at entry and not, and the reverse.
4. **One cell under two places with both roots non-null:** must still be one place (the old conjunct), including a
   whole-block O whose cell place is off under `tk`.
5. **A root null at the entry whose cell is written through the other place and read after the loop:** the value is
   havoced as in a program without the structure (`reach`): check no user relies on the old frame-preserved value [I:
   the change only removes branches, so no verified program should start failing].
6. The same-root clause of the helper: no program found that reaches it (`add_place` compares different keys; the heap
   site skips its own root), so it is untested code; drop it or keep it is a choice.

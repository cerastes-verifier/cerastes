# Carriers of the lint's new limits for loops and `check`s with leaves (record 0082 item 11), Part F1b's text, mutator-land

Files: `S/mutator-land/carriers/` (`plant_carriers.py`, planted `.vpr` + map, `.verdict`); `verdict.py` of `S/tools` (viper_mutate's Silicon command and map reading). All text c23, from
the drafts' own kept Viper (binaries `S/frozen/g1`). Planted lines = lines of the `.vpr`. 3 Silicon runs. The lint was NOT run on the planted text: its rules for loop and `check` leaf rows are not built yet (lint-owner phase 2).

| fault (lint-owner rules.md (e)) | file, planted lines (change) | test that turns red, its `expect:` | before -> after | the final lint on the planted text (mutator-main; `lint_viper.py` sha256 `280bde25`, LINT F1B FINAL 3) |
|---|---|---|---|---|
| (1) sibling leaf used everywhere alike, in a `check` | `forall_struct_const_local_wrong`, L120-124 of `f_false_check`: every quantified row and the fact read field 1 (`y`) for field 0 (`x`) | `negative/forall_struct_const_local_wrong.c` (`false_check`), `check @ L25` | L25 lost (L34, L46 stay): carrier | lint clean (exit 0): a carrier, the row stays |
| (1) the same, in a loop | L232, L248-251, L261 of `f_false_entry` (clause, flag and framing rows) | the same file (`false_entry`), `invariant-entry @ L34` | L34 lost (L25, L46 stay): carrier | lint clean (exit 0): a carrier, the row stays |
| (4) binder-free `q->y` row against the sibling cell's place | `forall_struct_loop_binder_free`, L125 (entry run), L162 (end run): the framing test `q->y == q->x`'s cell becomes `q->x == q->x`'s | `negative/forall_struct_loop_binder_free.c`, `permission @ L26` | L26 lost, the file verifies: carrier | lint clean (exit 0): a carrier, the row stays |
| converse cover: a framing row asked over a further conjunct (record 0082 item 11 (5), counsel report 2 point 4) | `forall_struct_loop_global_unheld`, `f_guarded`: `q0 < 0` added to the antecedents of L107, L108 (entry run), L122, L123 (end run) and, for the lint's comparisons, L112-L115 (bound and flag lines) | `negative/forall_struct_loop_global_unheld.c` (`guarded`), `permission @ L49` | L49 lost (L37 stays): carrier (1 Silicon run) | lint clean (exit 0): a carrier |
| all rows of the SECOND read of one member in one clause gone (Audit BL B1's rest, the form of its `one_p1`) | `forall_struct_check_second_read`: `f_checked` L60-63 (bound, two `wildcard`, flag rows); `f_looped` L119, L137, L138, L152 (framing row of the entry run, bound line, flag line, framing row of the end run) | `negative/forall_struct_check_second_read.c`, `uninitialized @ L25` (check), `uninitialized @ L36` (loop) | check plant alone: L25 lost (L36 stays); loop plant alone: L36 lost (L25 stays); both: verifies: carrier | lint clean (exit 0), all three texts: a carrier |
| the flag line of a binder-free member read (`p[r].m`) in a loop gone (Audit BL S2) | `forall_struct_loop_binder_free_unwritten`, `f_second_y`: L93 deleted | `negative/forall_struct_loop_binder_free_unwritten.c`, `uninitialized @ L28` | L28 lost, the file verifies: carrier | lint clean (exit 0): a carrier |
| a second read's rows written over the first read's conditions (re-read of Audit BL, blocking 2; the form of `two_m1`, `twoloop_m1`) | `forall_struct_reads_apart`: `f_checks` L65-72 := copies of L56-63; `f_invariants` L128, L129 := L126, L127; L150-153 := L145-148; L167, L168 := L165, L166 | `negative/forall_struct_reads_apart.c`, `uninitialized @ L26` (two `check`s), `uninitialized @ L38` (two invariants) | check plant: L26 lost (L38 stays); loop plant: L38 lost (L26 stays): carrier (2 Silicon runs) | lint clean (exit 0), both texts: a carrier |

Limits (2) (a further conjunct), (5), (6) are listed already; (3) (`old` of a leaf) is commit 4's.

**mutator-main, the last column** (`S/mutator-main/carriers/`; `scripts/lint_viper.py` sha256 `7d5da0895164674542d386e7fcb7a59fb26e450eb81690f20bf49089098469ac`, `CERASTES_JOBS=1`; all re-linted with
it, `*.lint-final`; the earlier column text was from `9e27e9ca`). The first three sources were emitted again with `S/frozen/b2` (Commit 3's text). The binder-free file is byte-identical to mutator-land's;
`forall_struct_const_local_wrong`'s differs in lines 249-251 (the named array's flag line and value now hold the framing test). No line moved, so the same lines were planted: the planted line numbers
above stand. Silicon (3 runs) on the replanted files gives the column "before -> after" again. The unplanted originals are lint clean too. The sentence above that the lint was not run is mutator-land's,
before the rules were built.

The converse row: emitted by `S/frozen/b2` (`unheld.vpr`, lint clean unplanted), planted by `plant_converse.py` (result `converse.vpr`, `.verdict`). Narrower plants are refused by the lint:
L107,122 alone (7 problems), with L113 (6), with L112,113 (5), with L108,123,112,113 (3); only the set of eight lines lints clean. The `.v` rows were vacuous before the plant.

**The last two rows and the hash.** Every planted and unplanted text of this table was linted again with `lint_viper.py` `9a04bba8702d8b99bda14a42b04440abbc9707899e0071aff740cb5d4fd1a08f` (`mutator-main/carriers/lint-all.sh`,
`lint-final2.txt`): all exit 0, so no row is refused and each limit stands with its carrier. The two new sources were emitted by `S/frozen/b2`; lines deleted and the map renumbered by `plant_drop.py`
(`*.verdict` beside it). A bound line stands only for a named array: keeping it (L137) while the second read's framing rows are gone IS refused ("the bound line .. is not asked over what a framing row of
that read before the loop is asked over"); the auditor's `one_p1` is over a pointer's range, has no bound line, and lints clean too.

**FINAL 3.** Every text of this table, planted and unplanted, was linted again with `280bde25d87238f3e8aebe82ed7d761746af2c78096e281143cd7cb2af26633c` (`lint-all.sh`, `lint-final3.txt`): all exit 0, so no
row is refused; the column header's hash is this one, and the paragraph above about `9a04bba8` is the run before it.

Added by the orchestrator (counsel 3, point 4): **the framing rows of a binder-free `q->y` dropped** (Audit BL's plants `S/auditor-bl/v/bf_p1.vpr`, `bf_p2.vpr`; its Silicon run: the error of `negative/forall_struct_loop_binder_free.c` is lost, the file verifies): both lint clean (exit 0) on lint_viper.py 280bde25d872: the limit and its carrier stand. The sentence above that narrower plants of the converse cover are refused was measured on 7d5da089, not on 280bde25.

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

**mutator-a2, Part A2 (lint_viper.py `6094e5c786567ca0f0b36b00e9c4ea2a7f641acead755b5522235ca527e2cf2a`, frozen `o2`, c23; files in `S/mutator-a2/carriers/`, `CERASTES_JOBS=1`).**

| fault | file, planted lines (change) | test that turns red, its `expect:` | before -> after | lint |
|---|---|---|---|---|
| (3) `old` of a leaf's value read dropped, the clause's only `old` read of that member (`old_dropped_o2.vpr`, `plant_old.py`) | `forall_struct_old_loop_wrong`, L465-466 of `f_claims_x` | `negative/forall_struct_old_loop_wrong.c` (`claims_x`), `invariant-preserved @ L75` | L75 lost in the Silicon run | REFUSED (L465, "the old flag line .. serves no value read of it under `old` here"): no limit, no row |
| 0082 item 11 (6): `old` dropped from one of two reads of a member under `old` in one clause that reads the member in both states (`old_one_of_two.vpr`, `plant_two.py`) | the same file, L669, L685-L687, L706 of `f_two_reads`: `old(T ? R.v_int : 0)` of the `== 1` read -> `(T ? R.v_int : 0)` wherever it stands; the `>= 0` read keeps its `old` | the same file (`two_reads`), `invariant-preserved @ L112` | L112 lost (L33 L47 L61 L75 L89 stay): carrier | clean (planted and unplanted): a limit with its carrier |

**mutator-a2, the two further limits of A2 (counsel report 4 points 1 and 12; the same lint `6094e5c786567ca0f0b3`, frozen `o2`, c23; `plant_rows.py`).**

| fault | file, planted lines (change) | test that turns red, its `expect:` | before -> after | lint |
|---|---|---|---|---|
| an `old` added to one of two current reads of a member in one clause (`old_added.vpr`) | `forall_struct_old_loop_rows_wrong`, L103-104 of `f_adds`: the second current read (`== 0`) `(T ? R.v_int : 0)` -> `old(T ? R.v_int : 0)` | `negative/forall_struct_old_loop_rows_wrong.c` (`adds`), `invariant-preserved @ L51` | L51 lost (L65 L78 stay): carrier | clean: a limit with its carrier |
| two reads of one leaf in one clause, one current and one under `old`: the entry read's framing rows gone and the old flag line over the current read's conditions (`old_rows.vpr`; Audit OL's `a1`) | the same file, `f_raised`: L198, L234 (the framing row of the entry read, both runs) deleted, map renumbered; L214 takes L213's antecedent before `==> old(..)` | the same file (`raised`), `permission @ L65` | L65 lost (L51 L78 stay): carrier | clean: a limit with its carrier |

**mutator-a2, Audit OL blocking 1 (c) and (d) (lint `6094e5c786567ca0f0b3`, frozen `o2`, c23; `plant_two_more.py`, one planted file `swaps_two_clauses.vpr`, one Silicon run).**

| fault | file, planted lines (change) | test that turns red, its `expect:` | before -> after | lint |
|---|---|---|---|---|
| the states of the two reads of a member in one clause exchanged (`p[k].y <= old(p[k].y)` lowered as `old(p[k].y) <= p[k].y`) | `forall_struct_old_loop_rows_wrong`, L428-429 of `f_swaps` (the clause wherever it stands) | `negative/forall_struct_old_loop_rows_wrong.c` (`swaps`), `invariant-preserved @ L101` | L101 lost (L51 L65 L78 stay): carrier | clean: a limit with its carrier |
| a second clause's entry-read rows standing over the first clause's conditions | the same file, L521, L539, L560 of `f_two_clauses` (framing rows and flag line): `k < n` -> `k < n - 1` | the same file (`two_clauses`), `permission @ L115` | L115 lost (L51 L65 L78 stay): carrier | clean: a limit with its carrier |

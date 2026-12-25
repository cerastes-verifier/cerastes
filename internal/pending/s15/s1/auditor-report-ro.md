VERDICT: GO, nothing blocking. I found one store that passes the new RO5 and verifies in Silicon; its text also grants permission by a tagged `inhale` (S1). Three "should fix" (S1 to S3, a few lines each), four notes.

Audited: `scripts/lint_viper.py` b6e1a787..., diff sha256 8ab87bd4..., against `383163a5db`. [R] = reproduced here, [I] = inferred. Scripts: `audit-ro/{two,cmp2,muts,muts2,muts3,mk}.py`, `sil.sh`; probes `audit-ro/p/`, mutants `audit-ro/mut/`.

## Issues
1. **S1, should fix.** `scripts/lint_viper.py`, `ro_body`, the RO4 branch (`inhale|exhale|assume` and `hits`): it reads only lines that NAME the block, not a local tied to it.
   `inhale acc(p.v_int, write / 2) && acc(p.d_int, write / 2) // cerastes:inhale-ok 0032 test`, `p` tied to K, then the row and the store: the old lint refuses the text (2 lines, RO5), the new one is clean, and **Silicon verifies it** [R: `mut/inhale.vpr`, "finished verification successfully"; the store writes the value K already has, so the value rows hold].
   The gap in RO4 is older (the same `inhale` without a store is clean in both lints [R]); RO5 was its backstop. Not blocking: it needs an `inhale-ok` tag, an untagged one is refused, and none of the 22,469 merged texts has a line that starts with `inhale` or `assume` [R].
   Fix: in that branch refuse an `inhale` or `assume` that names a tied local. (Not `exhale`: a scope exit may name a local tied by a comparison.) Plus a test and a mutant.
2. **S2, should fix.** `ro_store_behind_its_row`: "directly" is read on the text the earlier views have blanked. An accepted freeze between the row and its store passes, scalar (`exhale acc(v_x.., write / 2)`) and array (`fz_arr_int`) [R: `muts2.py`]. The docstring and record 0078 item 13 say that no line stands between.
   No hole found: the variant where the store's local points to the frozen one is refused by the freeze rule [R], and Silicon refuses the row in the scalar text [R: `mut/freeze_between.vpr`]. Whether a blanked line of a kept walk (record 0077) can assign the store's local: not determined; reading the raw text settles it.
   Fix: read the row and the adjacency on the source before the views (`unviewed`).
3. **S3, should fix.** The `v_T` line is matched by its start only. Viper takes two statements on one line [R: Silicon parses them], so `p.v_int := 3 q.v_int := 9` (second store without a row) and `p.v_T := 66 p := q` (the `d_T` store then goes elsewhere) are clean in the new lint, refused by the old [R; the reassignment on 13 of 16 stores, the other 3 refused by a function-pointer rule].
   Silicon refuses `mut/two_on_v.vpr` at the first store's row [R]. The weakness is older for other lines: a tied store appended to any ordinary assignment line is clean in both lints, and Silicon refuses it itself ("Assignment might fail") [R: `mut/ordinary_line_tied.vpr`].
   Fix: exactly one `:=` on the admitted `v_T` line; better, one statement a line in every body of a tagged file.
4. Note. The `v_T` store alone, without its `d_T` line, passes. Harmless (the row stands in front).
5. Note. The pair passes in a `__wf` method too, where the lowering writes no store. Harmless.
6. Note. RO5's comment "the row cannot hold while the block is held at `write / 2`" holds only with RO4, and outside the dead branches of record 0075 item 11 (e). Say so there.
7. Note, older. For a call through a tied local the lint does not ask for the full-permission rows, nor compare the amount in a user contract's `owns` (question 3).

## Question 1: can a store not stopped by its row pass?
42 classes of hand-made mutants on 16 stores (4 probes, both fixtures, one mode of each of the 8 tests), both lints [R: `muts.py`].
- Refused on all 16: something appended to the row's line; the row continued on the next line, or its `assert` split over two lines; a label, `goto`, `exhale` or brace between; the row in a branch and the store behind it or in the `else`; a jump over the row; the row in a comment; `d_T` alone, before `v_T`, twice, of another field or another local; a second pair behind one row; a second statement on the `d_T` line; the map entry missing, doubled (same or another category), of another category, `internal`, with another error id, or on another line; no map; an empty map.
- The owner's tests cover another local, another field, weakened amounts, a conditional row and a reassignment on its own line: `ReadOnlyCastStoreTests` 5/5, `RoCastClassTests` 2/2 pass here [R].
- Accepted and right: a label or a new assignment of the local BEFORE the row; a `//` comment or blank line between; a further map entry on the store's own line.
- Accepted and not intended: issues 1 to 3.
- Behind all this, Silicon asks `write` for a field assignment itself: a text with the row dropped fails with "Assignment might fail" [R: `mut/norow.vpr`].

## Question 2: anything else let through?
No. [R] The 387 texts: 28 RO5 lines gone, in the 14 files of the 8 tests, 0 added, 0 others. All 494 texts of `merged/{vpr,st}` that hold the tag: 0 problems in both lints. [R, by reading] The one new `continue` needs a tied receiver, and nothing is tied in a file without the tag. The owner's 22,469-file run was not repeated whole.

## Question 3: `memcpy`, `memset`, `strcpy`, an `owns` lend
Each is stopped: real runs give `permission` at each of the four calls [R: `p/cpy.c` L4, L5, L6; `p/lend.c` L7]. The rows before the call ask full permission, mapped `permission`.
The lint does not hold those rows in place: dropped, or weakened (the library calls to `write / 2`, the lend to `> none`), the text is clean in BOTH lints [R: `muts3.py`]. The callee's precondition still stands behind them, checked by Silicon and mapped `internal`: for the three library methods the lint refuses `write / 2` in it; for a user's `owns(*q)` contract it does not (both lints) [R]. Older than this change, and the change does not touch it.

## Question 4: does Silicon refuse by that row?
Yes for the two looked at: `const_conv_find_write_readonly.c` (c23) L31 and `const_conv_readonly_cast_write.c` (c++20) L14, both `permission` as expected [R]. For the first, the message is that of the row's map entry (line 219 of the fixture `local.vpr`). A probe with stores in both branches (`p/cond.c`) reports both. The other six tests were not run here.

Verifier runs: 10, at most 2 at a time, through memrun. No process left running. Nothing written outside `audit-ro/`.

# Audit L1 (Opus, 2026-12-28, 16:23Z to 16:48Z): the lint's SF3, SF4, SF5 of Part P, snapshot l1 = 327f379e40
**Verdict: nothing blocking. SF4 is closed. SF3 and SF5 are closed in part: four should-fix (S1, S2 nets with holes; S3, S4 false refusals, fail closed).** No wrong verdict of the tool follows from any [I]: Silicon checks the lent amount at the call, and the encoder refuses the stores of S1 today.
On the word "blocking": S1 and S2 are holes in nets that item 13 names ("the one place where .. is a stored value", "by their exact texts"). The nets stand for the plain spellings and are not absent, so I rate them should-fix, as Audit PL rated the whole of SF5. S1 is the one to close before Commit 7.

[R] = run or read by me; [I] = inferred. Lint: sha256 29fb00ef48b9 (= the lint-owner's report). Everything under `$S/audit-l1/`: `snap/` the snapshot, `base/` 9a8af61c23, `src/ g/ h/` programs and texts, `t*.py` the edits. No Silicon verdict was taken: a program I call right is right by my reading, and the encoder accepted it.
Texts come from a copy of `$W/build/cerastes` (built 07:08Z, before the snapshot; it has Part P; `BUILD-READY` did not stand). Session 4 records its texts of p3 and of the final tree as the same.

## Should fix
**S1. SF5 is not closed for two spellings the lowering itself writes** (`lint_viper.py`, `ro_stores_address`, 29522, and its use in `ro_body`). [R] Method: `g/store_mut.c` stores a mutable array's address in eleven forms; in each emitted line I put `ga_K` for `ga_M` (`t6.py`).
- Refused: `K`, `&K[1]`, `&*K`, `K + K[0]`, `&K[K[0]]`.
- CLEAN: a second element step, `gp = &(K + 1)[1]`: `loc(block_of(loc(block_of(ga_K), offset_of(ga_K) + 1)), offset_of(loc(..)) + 1)`.
- CLEAN: a conditional, `gp = c ? K : M`. The lowering writes no `?:` there but `t__2 := loc(block_of(ga_K), ..)` in an `if` and then `t__3.v_ptr_int := t__2`. The arm that the rule reads is a form I found nowhere in 1,038 texts.
- CLEAN too, not written by the lowering as far as I saw: `loc(block_of(loc(GB_K(), 0)), ..)`, `loc(member(ga_K, 0), 0)`, `loc(block_of(c ? ga_K : ga_M), 0)`, a missing blank after the comma, an unparenthesized nested `?:`.
- Cause: the rule lists three spellings to refuse and passes the rest; the store branch then `continue`s before `ro_body_line_problem`. That is not positive identification.
- Fix, tried (`t11.py`): in a store to `v_ptr_*`, take out every `loc(..)` that ends in a field read; any `ga_K` or `GB_K` left is refused; so is a `t__N` assigned such an address. 0 reports on 953 texts with a tagged block (230 pointer stores), and it catches the forms above. A program's own pointer local (`v_..`) stays allowed, as record item 5 says. The try does not yet follow an address formed from such a temporary (`gp = (c ? K : M) + 1` is `loc(block_of(t__11), offset_of(t__11) + 1)`).

**S2. SF3's guard licenses itself** (`ro_call_guards`, 31218; `_held_row_unguarded`, 30662). [R] `G` may be the antecedent of any `==>` row of the call, and the holding row `assert G ==> (perm(..) >= A)` is one. On `ro_gp_guarded` (`t3.py`, `t3b.py`), CLEAN with `(false)`, `(1 == 2)` or the negated guard:
- as the antecedent of one or all three holding rows (which is the row dropped);
- as the guard of every amount, the call's argument included: `((false) ? <own amount> : write) / 2` lends `write / 2`, so the subtraction that the rule demands is gone;
- in the call's argument alone, when one holding row, or a row `(false) ==> (true)`, has it.
The range form is the same: the range row under `(false)` or the negated guard, and the rows' `if (G)` turned `if (false)`, are clean (the first was N5 of Audit PL).
- Fix [I]: take `G` only from the call's row `assert G ==> (perm(X) > none)` for the amount's own place `X`, and ask the same `G` in the holding rows, the amounts and the range row. A fault consistent in all of them stays invisible without the callee's `requires`.

**S3. SF3 is closed for one atom only: a guarded lend beside a second `reads` atom is refused.** [R] The amount is then `(G ? A : write) / 3`, and `_held_lend_unguard` (30669) reads ` / 2` alone. The unguarded form takes any number.
- `src/b1.c` (`p == 0 || reads(*p)`, the same for `q`, two pointer globals): 22 reports. `src/b3.c` (`p == 0 || (reads(p->a) && reads(p->b))`): 22. `g/guard_beside_plain_reads.c` (the second pointer is `&M2[0]`): 18. `g/designated.c` (`reads(gp) && (gp == K || reads(*p))`, the form record item 11 calls the way out): 14.
- Controls clean: the same without `gp` (`b4.c`, `b5.c`), without guards (`b6.c`), with one atom (`b8.c`).
- Reading any divisor is not enough: 12, 12, 12 and 2 reports are left (`t8.py`). I did not trace them; the share of a second pointer, `+ ((X == Y) ? (G ? A : write) / 3 : none)`, is in the refused lines. The new test `test_a_guarded_lend_through_the_pointer_has_the_lowerings_forms_only` pins ` / 3` as wrong; for a one-atom callee it is.

**S4. A call that stands directly behind another call is read with an empty region** (`ro_call_regions`, 31159; Part P's, older than SF3 to SF5, not in Audit PL). [R] In `f(..) + g(..)` the lowering writes the rows of both calls first and then both calls; the region of the second stops at the first.
- False refusals: `g/plainfirst.c` (`id(2) + grd(gp)`): 60 reports. `g/second_range.c` (`id(2) + rng(gp, 2)`): 5; the same with the operands exchanged: clean. `g/twocalls.c` (two guarded lends): 2, both on the second call's line.
- The range row's demand is gone there: in `second_range.c` the row turned `true` adds no report; with the operands exchanged it adds 2. The text is refused anyway, so nothing passes today; a fix of the false refusal alone would open it.

## Notes
- N1. SF4: a definition check's designation with `_pre` for `_post`, `!=` for `==`, or dropped is clean. It is N2 of Audit PL for scalars: only the function's own contract could tell.
- N2. `if (t == loc(GB_K(), 0)) { }` is refused where the file's pointer global has a mutable target (`hand/tp/tp_a.c`: 2 reports). The base lint gives the same 2: older than Part P.
- N3. The guarded range from a holder to a holder is still refused (`g/range_n.c`: 4), as the lint-owner's report says.

## What held [R]
- **SF3's finding:** g9's shape is clean (`ro_gp_guarded`; also nested and joined guards, an offset, two blocks, a scalar's `gp`, `owns`, a condition on the value, C and C++). Refused: terms dropped behind `G`, `/ 3` with one atom, `: none`, `: (write / 4)`, `<=`, `>`, `|| true` inside or outside, the guard twice, a guard no row has. Range row: dropped, another count, another block, `|| true`: refused.
- **SF4 is positive identification:** the ghost of `gp`'s own number against its own `K`, first cell, in `__wf` alone. Refused: another ghost, another global's block (two pointers, both ways), `block_of` only, a read of `N`, `null == &N`; `assume` and `inhale` of it, tagged or not; the ghost form in a check's `requires`. Clean: seven right contracts with it, among them `?:`, `||`, `60 / *gn`, two pointers.
- **SF5's finding:** the plain spelling, with `+ 1`, `ga_K` alone, `loc(GB_K(), 0)` and `loc(GB_K(), 0 + 1)` are refused. No right program is refused by it: the encoder refuses every store of `K`'s address that I tried (a boxed pointer, an array, a structure's member, a scalar's address).
- **No false refusal in the suite:** 1,038 regenerated texts of `const_ptr_init_*`, `const_stat_*`, `const_arr_*` (735 files, every mode): "1038 files clean".
- `hand/ts/` (6) and `programs/tp_g.c`: clean. `hand/tp/` (14): 4 clean; 10 have 1 to 4 reports, all with N2's message. The base lint gives the same two on tp_a, and the same count on three more (f, w, y); six not compared.

## Not reached
The two lint suites (not run), `lint_mutate.py`'s new class beyond reading it, SF4 in loops (my program had an error), and a Silicon run of any edited text (no share).

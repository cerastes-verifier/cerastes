# Audit L2 (Opus, 2026-12-28, 17:40Z to 18:14Z): the lint work of session 5, `s15-part-p` (29fb00ef48b9) to snapshot l2 = 2d1e45ae54 (644063a78902)
**Verdict: one blocking finding (B1), in the relaxation for S4: the region of a call now holds the rows of an EARLIER call, and three one-line faults in the rows of a lend through `gp` pass. Two of them the lint of `s15-part-p` refused. Two should-fix, seven notes.** S1 and S3 are closed; S2 is closed but for B1's form (c).
No wrong verdict of the tool follows from any of it [I]: Silicon checks the lent amount at the call, and the wrong amount ends in a false alarm or exit 3. B1 is "blocking" by the briefing's definition: record 0078 item 13 names "the own-amount row and the range row of a lend through `gp` by their exact texts".

[R] = run or read by me; [I] = inferred. No Silicon run: a text I call right is right by my reading. Under `$S/audit-l2/`: `src*/` programs, `g/` their texts (Part P's `frozen/c7`, through the hook), `x/e*.py` the edits, `x/sweep.py` and `x/sw-*.txt` the one-line mutants, `fix/` a trial fix (`fix/trial.diff`).

## Blocking
**B1. `ro_call_regions` (31295) no longer stops at a call, so `mine[call]` (31406) takes the rows of the calls of earlier STATEMENTS.** Lines are told apart by the temporaries formed from `gp`; a line that has none, or that has the wrong ones, is nobody's or everybody's. [R], one line changed each time:
| | text | edit | l2 | part-p |
|---|---|---|---|---|
| (a) | `src/two_store.c`: `f = rng(gp, 2); gp = t + 1; g = rng(gp, 2);` | the amount of the second call computed over `t__2`, the pointer `gp` held BEFORE the store (`x/e15.py`); the same in `two_st.c`, line 199 | clean | 8 reports |
| (b) | `src/two_st.c`, lines 202, 203 | a marked range row of the second call with the first call's count: the first call's `(t__3 <= 0) \|\| ..` row answers for it | clean | 1 |
| (c) | `src5/dg.c`: `f = grd(1); g = grd(f);`, `grd` with `c == 0 \|\| cerastes_reads(*gp)` | the guard of the FIRST call in the second call's argument, or in its amounts, or in its holding rows, or in all of them with its `> none` rows gone (`x/e9.py`) | clean | 28, but the right text has 28 too (S3) |
- Cause of (c): the callee names `gp` itself, so the place is `loc(GB_gp(), 0).v_ptr_int` in both calls, with no temporary; `ro_call_guards` keys the guards by place and joins those of both calls. `(false)` in the same places is refused.
- **Fix, tried** (`fix/`, 24 lines of diff): each holder call has its own run of group rows (RO3a hands them out in order, `pending`), so its rows are the lines from ITS run to the next run or the first call behind it, and its own line. (a), (b), (c) are then refused (8, 1, 3 reports). Clean with it: all of `testdata/part_sp`, my 11 probe texts (with `f(..) + g(..)` forms), and 198 regenerated texts (`fnptr_*`, `const_ptr_init_*`). It is a try: the group's first row is found by a pattern that I checked for arrays, scalars and the structures of the fixtures only.
- **Tests owed with it:** no fixture has two STATEMENTS that lend through `gp`, and no mutant class puts another call's place, count or guard into a call's rows. `two_store.c` and `dg.c` would do.

## Should fix
**SF1. `ro_atom_guard` (29122) is not positive identification: any parenthesized text without `GB_`, `.` and `old`.** [R] In `ro_guard_framed` and `src/cover2.c` the cover's guard as `(false)`, `(true)`, the negated guard, `(p_n__1 == 7)`, or the guard of the OTHER atom: clean, in the clause, in the exit row and in the definition check's bounds demand (`x/e2.py`).
- What it can cost [I]: in `__wf` the demand is `(G && C) || K`; with a weaker `G` it asks less. In a clause both arms read the same cell. A file without a `const` object has no net there either [R: `plaincover.c`, both lints clean with `(true)` and `(false)`], and the text was refused only because the form was unknown. So not blocking.
- Fix [I]: `G` is the antecedent of a clause of the same method `G ==> acc(lvloc(block_of(p)).lv, ..)`, `p` the pointer of `C`. The mutant class `ro-guard-cover` tries only a guard that reads `K`'s cell, which is what the function excludes by its letters, and it leaves out `__wf`; add `(true)` and the other atom's guard.
- The same line refuses a right text: `"old" not in text` hits a parameter named `threshold` (`src2/g_old.c`: 2 reports; named `thresh`: clean) [R]. Ask for the word `old(`.

**SF2. `lint_wf_own_ties` (33084) does not read a tie in parentheses.** [R] `requires (hvq_f_cellq__0__p_p__0_post(offset_of(p_p__0) + 1) == hv_0_post)` is clean; without the parentheses it is refused. `wf_fact_verdict` strips the wrap and accepts the tie, this function does not match it. The lowering does not write it today (18 own ties in the base's texts, all plain). Fix: `_strip_wrap` before the match.

## Notes
- N1. `ro_assert_block` (28987) takes any condition (counsel's point (i)) [R]: `if (false)` round the rows of a guarded range at a `return`, or at a lend of a mutable array, is clean. It is the state of every file without a `const` object (`plain.c`: both lints clean), and at a `gp` lend S2's rule ties the condition (refused: `(false)`, another atom's guard, another call's). The block's own rows cannot hide in it: under the `if`, dropped, weakened: refused.
- N2. One wrong guard in ALL rows of a call is clean (`x/e7.py`), as Audit L1 said: only the callee's `requires` could tell. If the lowering computes the guard once, that is the likely fault; Silicon then fails the call.
- N3. Older than this diff, both lints clean [R]: the call's amount ARGUMENT as a constant (`write / 4`, `none`), the other atom's amount, or two amounts exchanged (`x/e13.py`, `x/e14.py`): nothing compares the argument with the `A` of the rows `assert none < A`. Silicon does. Worth a rule: the argument is the text of its rows.
- N4. The divisor is asked of guarded amounts only; an unguarded `/ 1` or `/ 3` is clean, as before. `divisors` is there now and could serve both.
- N5. `ro_value_rest` reads `(let z == (ga_K) in z)` as a comparison: clean. The lowering writes no `let`.
- N6. False refusals left, the same in both lints [R]: `K[1]` beside a cell atom whose guard reads memory or a global (`src3/c_field.c`, `c_glob.c`: 3 each), `K[i]` beside a guarded cell atom (`c_idx.c`: 2), and the string-literal holder `g6s.c` (3).
- N7. A tie of an element's ghost `hv_e<n>` and a dropped tie are not seen, as the lint-owner's report says.

## What held [R]
- **S1:** 22 spellings of a stored address in `stores.c` (second step, `member`, `parent_of`, `block_of`, conditionals bare and wrapped, `old`, no blank, tab): refused; the one that passes is N5. Seven ways through a temporary (a step from it, a conditional, under an `if`, two on a line, two targets, an initialized `var`): refused, five by the store rule and two by the older line rule. Clean, as they should be: the program's own local that holds `K` (item 5), an element at an index read from `K`, a conditional of two pointers.
- **S2 within one call:** on `src3/gprange2.c` (two guarded ranges, then two calls in one expression) 33 of 34 edits are refused, the 34th is N2: the `if`, the range row (guard, count, `gp`, unguarded), the amount (guard, `/ 2`, `/ 4`, terms dropped), the `> none` row, the argument alone, the share's guard, a share dropped or negative.
- **No loss against part-p** in one-line mutants (guards, antecedents, divisors, temporaries, dropped terms, rows to `true`): `ro_gp_guarded` 308, `ro_gp_lend_range` 62, `two_guard.c` 614, `dc.c` 594: none that part-p refuses is clean now. `two_st.c` 198: three, all B1.
- **`ro_global_split`:** eight other texts in its place are refused (another operand, `!=`, another cell, a body, an `else`, `|| true`, `assume`, another local). It is default deny.
- **`lint_wf_own_ties`:** refused: slot `+ 1`, `- 1`, another state, an element's ghost, reversed, guarded, conjoined, `+ 1` behind the ghost. Over all 24,783 texts of `$S/base`: 18 own ties, 0 refused.
- **Right texts:** 102 tagged `fnptr_*` texts and 276 more (all 96 tagged `const_ptr_init_*`, 120 of the other `const_*`, 60 of `$S/base/st`): clean. Six test classes on the snapshot (GuardedRow 7, OwnTie 3, PointerGlobal 20, RoGuard 4, WfOwnTie 1, RoGp 3): OK.

## Not reached
- The full lint over `$S/base/vpr` and `$S/base/st`: not run by me. lint-owner-b's logs, same hash, say "1450 files clean" and "1425 files clean" (read, not repeated).
- `str_*` not regenerated (I stopped my own regeneration for time, its processes with it). The two whole suites: not run. The base lint `9a8af61c23` as an oracle: not used beyond extracting it.

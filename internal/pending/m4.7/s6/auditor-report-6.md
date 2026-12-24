# Audit L (record 0076 item 22), snapshot cc759fc59c against 938a3f7f6f: report

No `report.md` was written: my role bars report files, so this hand-back is the whole text. Probes, logs and scripts are in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/audit-l/` (`A` below; `S` is the session directory). Marks: [R] read or run this session, [I] inferred. Time used: 02:53Z to 03:34Z of the 90 minutes.

## Verdict

**No wrong program verified. The lowering, `check.cpp` and the encoder of Part L do what item 22 says; nothing in the snapshot's code is blocking.** One blocking item, in the lint patch (`S/part-l-lint.patch`), which is not in the snapshot.

## Blocking

1. **Lint patch: the cell-shape rule of item 15 is not applied to a call of a method with two instances** (blocking for the lint patch, not for the snapshot's code). [R]
   - Where: patched `scripts/lint_viper.py`, `lint_place_rows`, `if name in listed: continue` (line 9463 of my patched copy; `+` line 386 of the patch). It skips the `_PLACE_CELL_RE` test, and `lint_instance_lists` (line 9682, `passed = args[formals.index(root)]`) does not repeat it.
   - Programs: `A/lint/cell2/two_second_cell_slot1.vpr` and `A/lint/cell2/two_second_cell_blockof.vpr`. They are `b1_pos.c`'s call `f_swap2__8(&h->a, &h->b)` with the second cell written as `loc(member(v_h__0, 1), 1)` and as `loc(block_of(v_h__0), 1)`, in the call and in all 20 rows before it.
   - Result: `lint_viper: 2 files clean`.
   - Control: the same change on a one-place call (`A/lint/cell/one__cell.vpr`, from `pred_place_push.c`) is refused with "the cell argument of the call of `f_push__3` is a variable or `loc(member(v, k), 0)` (record 0076 item 15)".
   - With the first cell changed instead (`A/lint/cell/two__cell.vpr`), the only report is the generic shape rule on the plain held row. The later instance's row is the counted row, which `counted_lines` takes out of that rule.
   - Rerun: `. S/l1-wt/build/env.sh; CERASTES_JOBS=1 python3 -I A/lint/root/scripts/lint_viper.py A/lint/cell2/*.vpr`.

## Should fix

2. **The eight pre-registered tests do not pass as written** (`build/m4.7/s5/part-n-tests/two/`). [R]
   - Each reports `overflow: signed int subtraction may overflow` at L64, the clause `nodes_count(*a) <= INT_MAX - nodes_count(m)`. The two `verified` ones fail; the six negatives show a second error line.
   - Not Part L's: `f__wf` knows only the C type's range of a getter value, not the getter's `ensures`. The frozen Part T binary says the same with one instance (`A/p/w_one.c`, `A/p/w_two.c`).
   - With `0 <= nodes_count(*a) && 0 <= nodes_count(m) &&` put before the clause (`A/p/two/`), all eight do what their `expect:` lines say in C23; the two positives also verify in C++20.
3. **Invariant 2, the weak pair row** (`(a != b) || (a == null)`, `nullable_predicates_apart`, `src/vir/lower.cpp:10742`). [R]
   - Nothing in the tests or the self-test fails at that row: `pair22_two_predicates_same_pointer` fails at the held row (L106), as the record says it must.
   - Record 0074 item 20 has the precedent: a hand-made `.vpr` pin in `tests/viper-smoke/`, here from `iso_pair`. Otherwise the owner's word that the record's sentence is the exception.
   - The snapshot also holds no C test for any Part L rule, as your briefing says. The self-test has a failing case for every other rule; I ran six of them (below).
4. **Record wording** (`internal/decisions/0076-function-pointers.md:561`): "Two different predicates in a loop invariant stay refused (M8)". [R]
   - The binary accepts them with the strict row `p != q` at entry and back edge (`A/p/r_loop_two_preds.c`), byte for byte as the Part T binary. Record 0074 item 10 and the lowering's comment say "keep the strict row". Fail closed; documents only.
5. **Lint, older than Part L: a loop's instance rows can be dropped unseen.** [R]
   - Replacing the loop's counted row by `assert true`, by the pair row alone or by `a != b`, or the first instance's held row or a liveness row by `assert true`, leaves the lint clean. The patched and the snapshot's lint agree on the six counted-row mutants (`A/lint/loop/`, "7 files clean" each); the three held and liveness mutants (`A/lint/loop2/`) ran on the patched lint only.
   - The loop's two leak bounds are held (4 mutants refused).
   - Viper's own invariant check stands behind these rows, so no wrong program verifies; the cost is the category (`internal`).
6. **Lint patch, a return's instance over the result** (line 9702 of the patched copy). [R: read, not run]
   - The term is taken from the rows themselves: any `x` of a `perm(lvloc(block_of(x)).lv) == write` row that makes the block match. A block over a value that is not the returned one would be accepted. The emitter writes `res` there (`a1_pos.c`, `companion`). For the lint's own re-read.

## Notes

7. **Question 826, the four changed self-test cases.** [R: diff read; `st rc=0` on the frozen build]
   - Each change is what item 22 dictates. `predbody_a3_pair_same_pointer` still fails `permission` (the counted row, two errors at one line). `predbody_a3_two_null_instances` now fails at the callee's own `a != b` (`precondition`). The two `seqb_pair_*` cases only count texts (4 to 7, 4 to 11).
8. **The plan's L flips, as the snapshot stands.** [R]
   - `N/pred_rec_pair_two_nulls.c` and `N/pred_seq_pair_call_two_nulls.c` report `precondition @ L66` against `expect: error permission @ L66`.
   - `N/pred_place_reject_second_instance.c` reports `leak` at L37, L44, L51 in both modes (`S/l1/rejections.txt`).
   - All three are listed in the plan's §1.
9. **The snapshot's own lint refuses the changed programs** (38 problems in the first 6 of the 30 files), as expected until the patch lands. The patched lint: 30 of 30 clean, and my 16 probe files clean. [R]
10. **Giving up one of two lists with the lone atom** (`ensures(cerastes_owns(*b))` after two places, `A/p/e_lists_lone.c`): the callee keeps cell `*a`, and the caller fails far from the cause (`lifetime: the address of x may still be in use` at its scope end). Fail closed; the one-place form already does this. [R]
11. **An unpartnered `owns(*b)` in an `ensures`** (`A/p/j_asym1.c`: `requires(owns(*a))`, two places promised) is accepted by the encoder. [R]
    - The callee fails (`permission: returns *b without holding it`), so the file is rejected.
    - A `CERASTES_CHECK(false)` after the call in its caller is not reported: the caller's state is false there.
    - Fail closed while every such callee is verified in the unit: a bodiless one is refused (`A/p/r_bodiless.c`), a conversion is `function-type` (`A/p/e_fnptr.c`). Same class as the one-place ensures-only form. [I]
12. **A loop that reads or writes `*a` in a two-place function** is a false alarm (`lifetime` at the read; `A/p/i1_pos.c`, `scan_swap`). The pointee's liveness stays in the frame. Not compared with a one-place function. [R]
13. **No frozen build of exactly 938a3f7f6f exists.** `frozen/t1` is 6509541d (Part T before its audit fixes) and `frozen/a2` is 2cd4eb1b. I used both as "before". [R]

## Found sound, by attack point (all runs on `frozen/l1`, sha256 checked against `SHA256SUMS`)

- **1, the counted row.** [R: `A/p/a1_pos.c` verified in C23 and C++20; `a1_neg.c` 16 lines; `f1_neg.c`]
  - Fails with one unit where two are named: `keep(a, a)`, two copies, `keep(NULL, NULL)`.
  - Fails for an equal pointer that is not null: one variable, a copy, an unknown parameter.
  - Fails with either instance missing, and at a return (`return a;`, also with `a == NULL` and one unit).
  - The count is exact under symbolic aliasing: three units against two, two against one (L17, L25, L34, L43, L49, L60).
  - A place and a plain pointer to one node, a copy made before, `NULL` beside a place: `b1_neg.c` L56, L66; `m1.c` L14, L34.
- **2, the leak bound.** [R: `d1_pos.c`, `d1_neg.c`, `i1_pos.c`, `i1_neg.c`]
  - Function's end: a third null (`leak`), a dropped null (`permission`).
  - A landing inside a loop, with both, one or no instance in the invariant, and over two places: positives verify, twins fail. The leak is reported at the closing brace.
  - In a caller: a second unit left is `leak`; a third `unfold` is `permission`.
  - A user gets rid of a null unit through a variable (`struct node *z = NULL; CERASTES_UNFOLD(nodes(z));`).
- **3, two predicates.** [R: `c1_pos.c`, `c1_neg.c`, `e_nonnull.c`]
  - Both null verifies, also `keep2(a, a)` and `keep2(NULL, NULL)`.
  - Equal and not null fails at the held row of the other predicate, at a call and at a return.
  - A predicate without the null test keeps `a != c`, alone or beside a nullable one; that part is byte-identical to the Part T binary.
- **4, places.** [R: `b1_pos.c`, `b1_neg.c` 15 lines, `e2_neg.c`, `e_split.c`, `e_plain_ens_only.c`, `j_asym3.c`]
  - Four separation rows for two places, two for a place and a plain instance, in the record's order.
  - `swap2(&x, &x)` and `&g->a` twice fail at the atoms' row.
  - Two cells with one list, or one null unit, fail at the counted row.
  - The cell inside the other instance's node fails at the cross row in both orders (`keep_pm(&n->next, n)`, `keep_mp(n, &n->next)`, `swap2(&n->next, &y)`).
  - Two fields of one block verify.
- **5, vacuity.** [R] `check(false)` fails at each body's start, after a call, at the end, under `a == b` (after `check(a == NULL)` passes) and in the callers: 14 probes.
- **6, what relied on different pointers.** [R]
  - Getters: `g1_neg.c` 8 lines, `h1.c`, `h2.c`; `cerastes_old_value` over both; the measure (`r_measure_plain.c`, two `termination` twins); an old value in a loop invariant (`r_inv_old.c`).
  - `f__wf` keys its ghost values by the pointer, so equal pointers get equal values. [R: read]
  - No fold is inserted for a user predicate. [R: read]
  - The emitted Viper of my probes holds no `inhale` or `assume`, and the diff adds none. [R]
- **7, three instances; two in a loop and one in a contract.** `A/p/e_three.c` is byte-identical between `frozen/t1` and `frozen/l1`. [R]
- **8, the lint's row forms** (apart from item 1). [R]
  - 303 mutants of my own over five probe files (`A/lint/mk_mut.py`, `A/lint/mut/`): 299 refused, all of them rows of calls, returns and ends, 243 messages naming item 22.
  - Kinds: either disjunct dropped, `>`, `write` for both arms, arms swapped, `||` for `&&`, the count of the other value, the plain held row, the bounds, the weak row (10 of 10), the separation rows.
  - The 4 accepted are the loop's rows of item 5.
- **9, the programs that changed.** [R]
  - My own classifier (`A/mydiff.py`, not `rowdiff.py`): 30 files of 15 programs, every changed line a row replacement with matching terms (58 counted rows, 76 bounds).
  - The 54 other files that differ or are new between `S/t1/vpr` and `S/l1/vpr` are byte-identical to what `frozen/t1` or `frozen/a2` emits from the same source.
  - The 15 programs through the driver in C23: 5 verified, 8 at their `expect:`, 2 are the flips.
- **Encoder refusals** spot-checked: 16, all at their line (three instances, two predicates and a third beside a place, unequal lists, two lone atoms, a missing or late `owns`, one pointer twice, a guard, `restrict`, five getter forms, a predicate loop). [R]
- **Self-test:** 8 `pair22_*` files of the frozen build through Silicon: 6 fail exactly at their line, 2 verify. [R]
- **C++20:** the four negative files give the same lines and categories as C23. [R]

## Reproduced, and not

- **Reproduced:** il-analyst-b's 30 files of 15 programs and its row counts; the 5, 8 and 2 driver outcomes; "the plan's scan over-counted" (non-nullable pairs unchanged); edg-backend-c's one changed rejection outcome among tests present in both runs; the weak row's behaviour as S64 has it.
- **Not run:** `check.sh`, `run_tests.py`, the mutation lanes, `test_lint_viper.py`, `test_lint_mutate.py`, the patched lint over the whole of `S/l1/vpr` and `S/l1/st`, C++20 on most positives.
- **Not determined:**
  - whether the plain-instance argument at a call had a lint shape rule before the patch that the patch also skips (settle by reading `lint_predicates`' call rules);
  - whether a hand-made `iso_pair` pin passes the harness (settle by writing it under `tests/viper-smoke/`).

## Runs

About 75 verifier runs through `S/tools/memrun`, at most 4 at a time, none killed, none out of memory. The lint ran with `CERASTES_JOBS=1` on a private patched copy (`A/lint/root`, with links into `l1-wt`). I wrote nothing outside `A`, and no process of mine is left.

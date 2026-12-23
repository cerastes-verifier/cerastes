# Re-read R2 (M4.7 session 5): Part R's lint, the three widenings, the fix of Audit R's S2, and lint-owner-c's step 1

Object: `refs/tmp/m4.7-s5-c6` (ed950f3c; checkout `S/c6-wt`, binaries `S/frozen/c6`), lint diff `c6^..c6 -- scripts`, fix diff `p1..c6 -- src`; later, at the coordinator's request, `S/lint-owner-c/step1.diff` (live `W/scripts/lint_viper.py`, sha256 afede94c1d1806d7, 19 changed lines against c6's).
S = `$W/build/m4.7/s5`, A = `S/audit-r2`. Harness `A/mut.py` (one fixture, line edits or insertions with the map shifted, then the lint; `BASE=1` adds the base lint `S/m1-wt/scripts/lint_viper.py`); mutants `A/m/<id>.vpr`; programs `A/p/`, outputs `A/out/`.
[R] = read or run by me this session, [I] = inferred. Audit time 15:24Z to 15:48Z. Fourteen mutants first ran with a stray backslash in their text and were rerun clean; the results are the clean runs. About 190 hand mutants, 9 Silicon runs (one at a time, through memrun, 3 to 7 s each).

## Verdict

**No blocking finding.** No trusted line that I could build carries a false or unproved statement about an `fn_` element and passes the c6 lint, except the two forms the base lint also passes for plain integers (S2, S3: older than Part R). No wrong program verified in the five programs of the S2 fix. [R]

Blocking list: empty.

One thing the commit needs with it, not a soundness finding: **c6 as cut is red at its own lint stage** on 4 emitted Viper files and 3 self-test files (S1). Both fail closed; both have their fix in the live worktree.

## Should fix

**S1. c6's lint refuses seven files that c6 itself emits (fail closed).** [R]
- `fnptr_tab_struct_array_init.c.{c23,c++20}.vpr` and `negative/fnptr_tab_struct_array_init_hole.c.{c23,c++20}.vpr`, lines 53 and 55: the two value rows of the trusted `copy_arr_fn_*` ("a quantified row states something of a function pointer's value"). These are the tests of the S2 fix. They are the only failures in the 1,408 regenerated `fnptr_*` files of `S/c6/vpr/tests/memory` (573) and `.../negative` (835) (`A/c6-fnptr-lint.out`, `A/c6-fnptr-neg-lint.out`).
- `S/c6/st/fnptr_arr_member_heap{,_wrong,_untested}.vpr:126`: the `calloc` tag has no typed view. lint-owner-b's action 1 is not in c6 (`c6-wt/src/viper/selftest_cases83.inc:266` has the old text); the live worktree has the new text at :266. I did not regenerate the three files from it.
- So lint-owner-b's "every Part R test that the front end accepts lints clean" holds for what existed when he ran, not for c6.
- **Step 1 of lint-owner-c** (`fn_copy_rows`): read, and mutated in place with the sha unchanged before and after. The four files lint clean with it. Exempt are exactly the two rows `d.v_<t> == old(s.v_<t>)` and `s.v_<t> == old(s.v_<t>)`, built from the method's own suffix, on lines inside a method that `is_pinned_array_copy` accepts (the whole pinned clause set). 17 mutants, all refused:
  - another `fn_` field on one side (K1: also refused by "one value flows between cells of two function types", record 0076 item 3);
  - the wrong source or destination (K2, K3, K14), no `old` (K4), `!=` (K5), a range or a number conjoined (K6, K15), a wider bound (K13);
  - the row in another method: `alloc_struct_0_tab` (K7a), `fnptr_ext_1` (K7b), `f_main` (K7c);
  - the method renamed to another suffix (K8), a row twice (K10), a row missing (K11), a null row added (K12).
  - Owed with it: its unit test and a mutant class. One was being written while I ran ([R]: his process edits `test_lint_viper.py` for `fn_copy_rows`); I did not see it finished.

**S2. A bare per-index value row on a block without the read-only tag passes, in a `requires` or an `ensures` of any method (Audit R N3's second mutant). Older than Part R: the base passes the same row for an `int` array.** [R]
- `requires loc(GB_g__0(), 0).v_fn_.. == 2` added to `f_reg__4` of `global.vpr` (T7b), the same as `ensures` (T7d): clean under c6.
- Plain-integer twin, `requires loc(GB_g__0(), 0).v_int == 1` (and `== 7`) in `f_bump__0` and `f_peek__1` of `global_array_calls.c.c23.vpr`: clean under c6 **and under the base** (J1, J2, J3).
- lint-owner-b states the limit for a method without a body. It also holds for a method with a body, where a `requires` nobody proves (an exported function) is an assumption.
- What a rule could key on: in the two files I read, a user's contract read of a global element is the framed read (`global_array_calls` :53, `contract_read` :92), never the bare `loc(GB(), c).v == literal`, which is the row shape of `program_start` and of a read-only group. **Not determined:** whether every user's read of a global is framed (scalars, structure members); the corpus settles it. Not for Commit 6; a line for the lint's next row.

**S3. The conversion-site half of the S2 fix has no test.** [R]
- c6 has `tests/memory/fnptr_tab_struct_array_init.c` (verified) and `negative/fnptr_tab_struct_array_init_hole.c` (null-dereference): a must-verify and a must-fail of the values.
- Nothing pins that a deep cell checks K. Ready programs: `A/p/s2a.c` line 16 (`function-type`), `A/p/s2b.c` (a variable of another K, refused), `A/p/s2c.c` (a folded element of another K, refused), `A/p/s2e.c` (a `pos_fn **` in a `unop *` cell, refused).

## Notes

- N1. **The liveness amounts of `cerastes_live` are not paired, in the new nested rule as in the base's plain one.** In `nest_int.vpr:47` the amount `amt_0` written `write`, `none`, `write/2` or left out, the clause moved to `ensures`, and an `ensures` with the full amount beside the `requires` with `amt_0` all pass (N8b to N8e, N9, N10, N11). The same edits on a plain structure (`fnptr_grant_live_only.c.c23.vpr:48,49`) pass under the base too (L1 to L5). `wildcard` is refused (N8a). So the widening adds nothing the base did not already pass; the limit is older.
- N2. Mutants that pass and must: another function's number that has a branch (P2b, R3b); a zero rest added to an unknown global, which is the text of a zero-initialized table (P6); an integer zero rest with a `bool` or function-pointer zero rest, the known-zero group (B2e, B3h); an element compared with another element under a user's quantifier, which item 10 allows (U14); `(framed read) == 2` in an `assert` of a body, which Silicon proves (W6). The text cannot tell these from right ones: they are the encoder's.
- N3. **Not determined:** whether the branch check of a literal is per type when two K have different branch sets. No fixture has two dispatchers with different branches (`fnptr_const_tab_two_types` has branch 1 in both). The message names the type's own dispatcher ([I]). A unit with K1 {1, 2}, K2 {1} and a K2 cell given 2 settles it.
- N4. `part-r-tests/memory/fnptr_tab_grant_nested_nothing.c` says `expect: verified`; on c6 it ends exit 1, `lifetime` at L30 (`fire` takes a share of `o`'s liveness and returns none). Its twin `_unmet` gives `permission` at L30 as written. Neither is installed. lint-owner-b's int probe `nest_int.c` has the same header and no Silicon verdict (its log is the no-Silicon hook's).
- N5. `check.cpp` and `selftest_cases83.inc` in the fix's diff: re-wrapped lines only in the first 30 changed lines of `git diff -w` that I read; `scripts/object_identity.py` would settle the rest (not run).

## Point 1: what the new rules accept that the base refused [R]

The base refuses every one of the 28 fixtures (a quantified permission over an `fn_` field, an `fn_` read-only block), so the question is what c6 refuses. Each line below is a set of mutants, all refused unless N2, S2 or N1 names them.
- **`zero_arr_fn_*`** (`forall_fill_loop.vpr:45,46`), 16: `== 1`, `!= 0`, `>= 0`, `0 == X`, a second conjunct inside and outside the parentheses, `(X) == 1`, a per-index `== 1` conjoined after the quantifier, a user's binder `q0` with `!= 0`, a value in the guard, a second `==>`, `&& false`, a wider bound, `true` as the guard, a range on the flag row. Two rules fire: `fn_row_problems` and the pinned contract of decision 0059 item 3.
- **`alloc_arr_fn_*`** (:34, :35), 4, and **`zero_arr_row_fn_*`** (`matrix.vpr:48`), 3: a null row, `== 1`, a value beside the permission, the flag set; pinned.
- **`program_start`, a mutable table** (`global.vpr`, `static.vpr`, `global_unknown.vpr`), 17: a zero rest from the wrong index either way, a number with no branch (9), an order, `== 1` and `!= 0` in the rest, a per-index row after the rest, a user's quantifier, a non-null row on an unknown table.
- **A read-only group** (`const.vpr`, `zero_rest.vpr`), 19: a literal changed in one holder's `requires`, in its `ensures`, in `program_start` alone; 9 in all three; `(-1)` in all three; the rest from 1 in all three (a contradiction with row 1); `== 1` and `!= 0` in the rest; a holder's bound changed; an index twice; an extra value row; a range row; a null row over the whole table in a holder and in `program_start`; a holder at full permission; an order in a holder row; **the tag removed** (both fixtures: "a share `write / D` on the rows of `GB_table__0`, which no tag names").
- **`fnptr_ext_1`** (`global.vpr`), 5: a per-index value, the same marked `type-clause`, a null row, a user's non-null quantifier, a value `requires` on the dispatcher: "not those of `fnptr_call_1`, clause for clause".
- **A lowering's row in a contract** (`fill.vpr:134`), 19: a range each way, behind parentheses, behind `old`, under `!`, in the guard; null, non-null, a number, another element, `old` without a label, `in Set(1, 2)`, `let`, a name, arithmetic, the cell as a condition, a disjunction of two numbers, the flag with null, the flag equal to a null test.
- **A user's quantifier** (`fill.vpr:136,162,191`), 23 (U14 is N2's): a number, an order each way, a name, a number as the other arm, a number written the other way, behind `old`, behind parentheses, inside a `?:`, `!= 2`, a disjunction of null and a number, a double negation, a C-bool wrap.
- **A loop's rows** (`fill.vpr:158,161`, `copy.vpr:172`), 9: a range, null, a number, the frame against another cell, `>=`, `!=`, `old` without a label, the old value plus one.
- **A typed view** (`member_calloc.vpr:136`), 4: `== 1`, `!= 0`, an else arm of 1, a range in the flag row.

## Point 2: the three widenings

Keep all three. Each is an exact shape; what would be wrong in each is refused.
1. **A constant index in the framed read of a call's row** (`cn` in `ro_strip_reads`). It is the base's own framed read with `0 + c` written `c`: the same guard, the same cell, else 0. On `contract_read.vpr:145`: the bound 3 written 4, an else arm of 1, another index in the read, another index in `block_of`, a lower bound of 1, a bare element read conjoined or disjoined: all refused (W1 to W5, W8, W9). **An installed test needs it:** `negative/fnptr_const_tab_contract_literal_hole.c` emits the shape on a tagged block in both modes. The base refuses the int twin `ct_int.c.vpr:101` and c6 takes it. The uninstalled pair `fnptr_const_tab_contract_read` and `_hole` run as written on c6 (verified; `precondition` at L32) and lint clean.
2. **`cerastes_live` of a structure that holds an array of structures** (`live_struct_wf_member_array_row`). Five conjuncts: `v != null`, the base's own well-formedness row of the same `v`, `offset_of(v) < len(block_of(v))`, the liveness permission. Refused: a member length of 3, an element's member length of 7, an element bound of 3, `== null`, `<=` for `<`, another variable in `lvloc`, `write/0`, `wildcard`, a sixth conjunct with a value, with an `fn_` non-null (N1 to N6, N5b, N12 to N14). Passing: the amounts of N1 above, as on the base. **No installed test emits the shape** (two patterns over the 14,866 Viper files of `S/c6/vpr`, no match: [R] for the patterns, [I] that none was missed); the lint's fixture `live_nested.vpr` and its unit test are what pins it. The base refuses the int twin `nest_int.c.vpr:47`.
3. **Unknown global arrays of structures with a leaf that has no range** (`_no_range_leaf`). The exemption holds only in an unknown group. On `unknown_bool_struct_arr.vpr` and `unknown_struct_arr.vpr`: the `int` leaf's range dropped; a zero rest for the `bool` or function-pointer leaf beside the `int` leaf's range, after it and before it; `true`, non-null, a number, a range for that leaf; the `int` leaf's zero rest alone; a narrower `int` range; a per-index row after the quantifiers: all refused (B1 to B3i but B2e, B3h). The base refuses the unmutated `bool` unit ("given for 1 of the 2 leaves") although a `bool` states no range (decision 0063 item 9).

## Point 3: the S2 fix [R]

`init_cell_value` now reads a function-pointer cell as `init_element_value` does: a constant through `fn_initial_constant`, an expression through `value_as`, each with the cell's own type from `steps_type` (`c6-wt/src/backend/encode.cpp:39194`, caller :5193).
- `A/p/s2a.c`, a structure with a `pos_fn *[2]` and a `small_fn *[2]`, in C23 and again in C++20: the same nine errors both times. Eight are the wrong lines: `function-type` at 16 (`zero` in a `pos_fn` cell), `precondition` at 22, `check` at 28, `null-dereference` at 34 (a hole), 39 (a written null), 45 (a folded null), `check` at 50 and 56. The ninth, `overflow` at 65, is my own `ok_all` (its sum is unbounded); its two checks at 62 and 64 raise nothing. Both Viper files lint clean under c6.
- `A/p/s2d.c` (cells of `unop *`): `null-dereference` at 10, 16, 22; `ok_pp` raises nothing.
- Refused at their line 10: `s2b.c`, `s2c.c`, `s2e.c` (S3).

## Point 4: the two replaced unit tests [R]

- `FnCellUnitTests.test_an_array_of_function_pointers_is_refused`: asserted the two refusal texts that Part R removes, nothing else. The fixture `q76_cells/arrayed.vpr` is unchanged and lints clean; the new test adds a range mutant of it.
- `FnCellValueTests.test_no_quantified_permission_over_the_cells_fields`: asserted the removed refusal **and one acceptance** (`forall k .. ==> C != 0` gives no problem). The new test asserts that row refused. That is tighter, and it is the rule that refuses the copy rows of S1.

## Reproduced or not

- Reproduced: the 490 mutants of the three new classes over `q76_elems` (362 + 112 + 16, none clean, `A/mutate-contracts.log`); `FnptrElementTests`, `FnCellUnitTests`, `FnCellValueTests` on c6 (27 tests OK); the three self-test files of his action 1; the base's refusal of each int twin.
- Not run: the full suites (2,818, 125, 121), the corpus of 19,296, `run_tests.py`, `check.sh`, the VIR self-test.

## Not reached

`lint_mutate.py`'s own diff (the mutators were run, not read); `_FnCellReader` beyond the diff's hunks; record 0067 (not re-read; 0076 items 2, 10, 11 were); a predicate with a quantified permission over a table; a function or domain that reads an element; the `.map` text changes of the fix; clang and gcc native runs.
Processes: none of mine left. Written: `A/` and this report only.

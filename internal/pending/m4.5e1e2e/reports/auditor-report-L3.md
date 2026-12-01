<!-- Audit round L3 (the lint only), saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-tm-f1 d1957893 -->

# Audit round L3 (the Viper lint only): snapshot d1957893, diff against 93761421

All measurements ran in lane `audit` (HEAD d1957893, `git status --short` empty before and after), under `matt@clang4.cpp.al:~/cerastes-e1e2/audit/build/audit-L3/` (container path `/work/cerastes/build/audit-L3/`, 146M). The full report is saved there as `report-L3.md`; a local copy with my tools and probe sources is in `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/l3/` (the report is `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/l3/out/report-L3.md`).

Lint copies in that lane directory: `L3` = d1957893, `A2` = 93761421, `C8` = b4c4966a (Commit 8), `B0` = cd6ffb4c (session base); `X0 X1 X2 X3 XD XS` = the snapshot's lint with one admission removed.

Paths: every `scripts/...` path below is under `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/` (so `scripts/lint_viper.py` is `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/scripts/lint_viper.py`). Short names `pa/`, `pc/`, `pd/`, `pe/`, `pf/`, `pg/`, `ph/`, `sil/`, `sil2/`, `out/`, `tools/` are directories of the lane's `build/audit-L3/`.

## Verdicts

- **The boundary of question 357 in this diff: not held at one place, by effect.** No amount, guard or kept-flag rule was rewritten: `index_row_problem`, `range_atom_row_problem`, `_loop_conjunct`, `lint_copy_source_rows`, `agg_place_problem` and `lint_scope_exits` are unchanged (AST comparison), and `block_row_problem` gained only a refusal. But admission (1) (`scripts/lint_viper.py:7858-7864`) makes `assert` rows of the kept-flag form `old(F.d) ==> F.d`, the type's range, `flag ==> range` and the flags row under a guard clean over a chain of two member steps below a slot of a global array; all were refused at 93761421 (finding 3). The text is synthetic: the lowering emits no such chain. Separately, every kept row over a shape (ii) matrix leaf is newly clean (97 real `old[label]` lines), through unedited rules, which is what (E) intends.
- **Admission (1): stands with a change.** The slot must not make deeper chains bound outside the flags-row restriction, and the matrix part must be cut back (finding 3).
- **Admission (2): stands with a change.** In a one-table unit it does what its author says and every nearby mutant is refused. As built it newly refuses the real Viper of verifying programs with two global arrays of structures of different element types (finding 2), and it sits on the older defect of finding 1.
- **The rules of (E): stand.** The author's claim reproduces under three separate ablations, and the allocation rule refused every class I tried. One reservation: an element with two matrix members is accepted and verified by the build but refused by the lint (finding 5).
- **The briefing's last experiment was not fully met.** Guard and amount mutants of kept rows are not all refused: 2,210 of 59,869 mutants over shape (ii) are clean. The same mutants are clean on the cube and on two-binder rows at 93761421, so this is the older grammar, not a change of this diff (finding 7).

## Findings

**1. blocking for the close of the lint step; older than this diff (lint item 1, Commit 8 b4c4966a).** In a unit with two allocation tables, the rows of the trusted `program_start` that stand after an array of structures are not judged: `ensures false` lints clean.
- Where: `scripts/lint_viper.py:11087-11088` (`lint_vpr`: `if 0 in counts: continue  # one table explains every line of the group`) together with `scripts/lint_viper.py:1495` (`array_global_group`: `return end, None, problems  # one report: the rest of the rows are not read`). A per-table run that stops at the first group it cannot read reports nothing below it, and its silence counts as an explanation.
- Program (`pf/f1_sarr_then_others.c`, verifies, both modes):

      struct Q { int n; int a[2]; };
      struct R { int n; int a[5]; };
      static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}};
      static int plain[4] = {1, 2, 3, 4};
      static int x = 7;
      static int y = 8;
      int main(void) { struct R r = {1, {1, 2, 3, 4, 5}}; CERASTES_CHECK(gq[1].a[1] == 6 && plain[3] == 4 && x == 7 && y == 8 && r.a[4] == 5); return 0; }

- With line 80 of its Viper (the row of `y`) replaced by `  ensures false`, the two runs and their combination print:

      variants: [['struct_0_Q'], ['struct_1_R']]
      -- run ['struct_0_Q']: 1 problems
          F:80: a `program_start` row is `acc(<cell>.v_T) && acc(<cell>.d_T) && <cell>.d_T && <value> && acc(lvloc(GB_x()).lv)` ...
      -- run ['struct_1_R']: 2 problems
          F:58: the row group of an array global in `program_start` ...: the first row is not the value permission ...
          F:57: the length facts of the array of structures `GB_gq__0` are not followed by its row group
      -- combined: 0

  Silicon on that file (`sil2/f1_ensures_false.vpr`): "finished verification successfully".
- Also clean under the snapshot's lint on the same file: the row of `y` replaced by a second row of `x` (two full permissions); `false &&` put before `y`'s liveness conjunct; `|| true` after the value of `x`; `k < 4` to `k < 5` on each of the three quantified rows of `plain`; `acc(.v_int)` to `acc(.d_int)` on `plain`. In the one-table control (`pf/f2_one_table_control.c`, the same globals without `struct R`) each of these is refused.
- When it appeared: session base cd6ffb4c refuses the unmutated file (2 problems, the table collision); b4c4966a, 93761421 and d1957893 call the file and every mutant above clean.
- Extent in real text: of 23,188 kept files that I scanned in the lane's corpora, 310 have two or more tables and 260 of those lint clean. In those 260, `ensures false` in place of one `ensures` line of `program_start` is clean for 1,841 of 2,417 lines, in 130 files (12 in `build/audit-E3a`, 116 in `build/audit-E3b`, 2 mine). The same mutation in every other trusted method of those files is always refused (`alloc_<t>` 36, `alloc_arr_struct_*` 540, `alloc_struct_*` 12,377, `copy_arr_*` 288, `zero_arr_struct_*` 144).
- Not measured: whether a body or contract rule can be silenced the same way. One two-table unit with shape (ii) loops (`ph/h1_two_tables_wmat.c`) showed no new clean class among 992 kept-row mutants.
- The regenerated self-test output has no two-table unit (0 of 3,498 files), so `check.sh`'s lint of that output never exercises the combination.

**2. should fix (this diff, admission 2, `scripts/lint_viper.py:2253`).** The Viper of verifying programs is newly refused.
- `pe/e1_two_sarr_explicit.c`, `pe/e2_two_sarr_zero.c`, `pa/a9_gcopy_two_types.c` (exit 0, both modes): two global arrays of structures with an array member, of two element types (`struct Q { int n; int a[2]; }`, `struct R { int n; int a[5]; }`).
- 93761421's lint: `program_start` clean. d1957893's: `...vpr:56: the length facts of the array of structures `GB_gr__1` are not followed by its row group (decision 0064 item 9)`. With only the filter removed (`XS`) the line is clean again.
- The earlier clean verdict was itself vacuous (finding 1): under 93761421, 13 of 13 mutants of the second global's rows in `e1` lint clean (`k < 1` to `k < 2` on each row, `j < 5` to `j < 6`, a doubled flag permission, a negated flag row). So the filter turns an unjudged group into a refusal of real text. Reverting it reopens that; the repair is finding 1's.
- The same element type twice (`pe/e3`) stays clean. The authors' "NEW 0" holds on their corpora, and on the lane's (below); none of them has this shape.

**3. should fix (this diff, admission 1, `scripts/lint_viper.py:7858-7864`; the boundary).** The hunk adds the slot to `roots` (`:7863`), not only to `slot_roots`, and reads `_GB_ARRAY_FIELDS[g] is None`, which is also true of a matrix global.
- What it admits on real text (`pa/a1_gcopy.c`, `gq[0] = gq[1]`): exactly the copy source's flags row, with these bindings:

      ga_gq__0 := loc(GB_gq__0(), 0)
      t__4 := loc(block_of(ga_gq__0), offset_of(ga_gq__0) + 1)
      t__3 := loc(member(t__4, 1), 0)
      assert forall k: Int :: { loc(block_of(t__3), k) } ((0 <= k) && (k < 2)) ==> loc(block_of(t__3), k).d_int

  Placed after the copy call over the same block, these stay refused: count 3 and 1, lower bound 1, the negation, a guard, an extra antecedent, `exhale`/`inhale`/`assume` of the row, `old(F.d) ==> F.d`, `old[lh_0]`, the range, `flag ==> range`, values kept, every `assert` of an `acc` row with or without an amount. Two rows are clean there: the flags row over another field suffix (finding 7), and `exhale forall ... acc(F.v_int)`, which 93761421 did not refuse at its own line either. The four binding mutants (member 0, slot 1 of the member block, the decay local at slot 1, a literal index) are refused.
- (a) Two member steps below the slot escape the restriction. Grafted into `pa/a4_gmatrix_beside.c` after its copy call (`struct S { int a[5]; int n; }`, `static struct S gs[2]`):

      x__9 := loc(block_of(ga_gs__1), offset_of(ga_gs__1) + 1)
      w__9 := loc(member(x__9, 1), 0)
      u__9 := loc(member(w__9, 0), 0)
      assert forall k: Int :: { loc(block_of(u__9), k) } ((0 <= k) && (k < 5)) ==> (old(loc(block_of(u__9), k).d_int) ==> loc(block_of(u__9), k).d_int)

  Clean under d1957893; refused at its own line under 93761421 and under `XD`. Likewise the type's range, `flag ==> range` and `(0 <= 0) ==> (forall ... .d_int)`. Cause: `w__9` becomes a root in the pending loop (`:7865-7876`), and `u__9` is then bound without entering `flags_only` (`:7911` asks for a direct `loc(member(S, n), 0)`). The same graft below a LOCAL array's slot was already clean at 93761421 (`pa/a7_gcopy_local.c`); the admission extends that to globals.
- (b) The matrix part ties a row to another structure's count. With the slot rooted at the matrix global of the same file (`static int gm[3][2]`), the flags row over `loc(member(x__9, 0), 0)` is clean at `k < 5` (the count of `struct S`'s first member) and refused at `k < 2`, the matrix's own.
- Real text does root slots at a matrix global's decay local (55 lines in the corpora, e.g. `build/audit-A1/vir/e1e2e_gmat_to_row_param_owns.vpr`: `t__0 := loc(block_of(ga_gm__0), offset_of(ga_gm__0) + 0)`). Those files were clean without the admission, so cutting the matrix part back cannot refuse them.
- No real text has (a) or (b): the encoder rejects an element with a nested structure that holds an array (`pa/a3`) and a whole-value copy of an element with a matrix member (`pa/a8`). Every admitted row is an `assert`.
- The 22 newly clean corpus lines: all are `assert forall k: Int :: { loc(block_of(T), k) } ((0 <= k) && (k < 3)) ==> loc(block_of(T), k).d_int` with `T := loc(member(S, K), 0)`, `S := loc(block_of(GA), offset_of(GA) + E)`, `GA := loc(GB_G(), 0)`. Twelve are from programs that verify, ten from probes that fail verification by design; all were accepted by the encoder.
- Suggested change, not tested: keep slot locals out of the roots the pending loop reads (or put every local bound below a slot root at any depth into `flags_only`), and take the count from the global's own length facts in `program_start` rather than `member_counts`.

**4. should fix ((G): two open places its author does not list).** A regrouped clause, same tokens in the same order, still lints clean in two trusted clause sets, and each flips a verdict.
- One-table units only (748 real files with a clean base):

  | Method | `(X && Y) ==> C` to `X && (Y ==> C)` | `A ==> (B && C)` to `(A ==> B) && C` |
  |---|---|---|
  | `alloc_arr_<t>`, `alloc_arr_row_*`, `alloc_arr_mat_*`, `zero_arr_*`, `zero_arr_row_*`, `zero_arr_mat_*`, `zero_arr_struct_*` | 0 clean of 1,246 | 0 of 23 |
  | `alloc_arr_struct_*` | 32 of 639 | 32 of 90 |
  | `alloc_struct_*` (listed open) | 1,317 of 1,317 | 53 of 53 |
  | `copy_arr_*` (listed open) | 468 of 468 | none generated |
  | `program_start`, one-binder rows | 460 of 491 | 82 of 82 |
  | `program_start`, two-binder rows | 0 of 332 | 0 of 13 |

- The 32 of `alloc_arr_struct_*` are all its non-nested length facts (`scripts/lint_viper.py:5101`, `:5138`: `AGG_QUANT_RE` on normalized text, then `cons.split("&&")`). `program_start` reads `row = norm_viper(text)` (`:2221`).
- Verdict flip (`pg/g1_false_check.c`, `CERASTES_CHECK(plain[3] == 5)` with `plain[3] == 4`; cerastes exit 1). Each mutant below lints clean (`sil/ps_acc_row_R1.vpr`, `sil/alloc_arr_struct_lens_R1.vpr`), and Silicon then "finished verification successfully":

      was: ensures forall k: Int :: { loc(GB_plain__0(), k) } ((0 <= k) && (k < 4)) ==> acc(loc(GB_plain__0(), k).v_int)
      now: ensures forall k: Int :: { loc(GB_plain__0(), k) } (0 <= k) && ((k < 4) ==> acc(loc(GB_plain__0(), k).v_int))

      was: ensures forall k: Int :: { loc(block_of(r), k) } ((0 <= k) && (k < n)) ==> ((len(member(loc(block_of(r), k), 0)) == 1) && (len(member(loc(block_of(r), k), 1)) == 2))
      now: ensures forall k: Int :: { loc(block_of(r), k) } (0 <= k) && ((k < n) ==> ((len(member(loc(block_of(r), k), 0)) == 1) && (len(member(loc(block_of(r), k), 1)) == 2)))

  Both methods also state `loc(<block>, (-2))` for the liveness cell, which instantiates the trigger at `k = -2`.
- Could the lowering emit this unnoticed: a printer change that mis-nests `&&` under `==>` would make these postconditions false, and failing twins that pass through `program_start` or an allocation would then verify, so the test suite would notice. The lint would not.

**5. should fix or record ((E), `scripts/lint_viper.py:5174-5177`).** `struct W { int n; int m1[2][3]; int m2[3][2]; } v[2]` is accepted and verifies in both modes (`pd/d3_two_matrices.c`; round A2's `build/audit-A2/pa/a_init.c` too), and the lint refuses its Viper (18 lines). The comment "the lowering's text for two is not yet seen" is out of date: round A2's corpus holds that text. Record 0064 item 13 does not limit shape (ii) to one matrix member. No C-level test has two; the first one will stop `check.sh`'s lint step.

**6. note (question 380's rule, `scripts/lint_viper.py:10836-10852`, cut at `:10809`).** The tie is by (member index, count), as its author lists. Measured on `pg/g2_matrix_then_array.c` (`struct M { int m[2][3]; int a[4]; }`, `struct K { int n; int a[9]; }`): line 62, `requires (...) ==> (len(member(p_p__0, 1)) == 4)`, changed to `== 9` lints clean under both lints, beside line 66 which keeps `== 4`. Changed to `== 5` it is refused now and was clean before, so the rule only tightens. A fact standing after a nested quantifier on its line is not read by this rule; on line 57 another rule refuses the same change.

**7. note (older grammar that shape (ii) now shares, `scripts/lint_viper.py:6152-6166`).** Clean on shape (ii), the cube and two-binder rows alike, and identical under 93761421 on the two controls (126 and 1,112 clean rows, 0 differing):
- a guard that holds no permission, quantifier or labelled `old` before any loop conjunct, e.g. `invariant (0 <= 0) ==> (forall ...)` (626 mutants);
- an amount that reads no heap on a loop-entry or back-edge marked `assert` row, `acc(CELL.v_int, 1/2)`, `none`, `write` or a `Perm` local (288 rows, 144 before a loop label and 144 at the end of a loop body). Record 0059 item 7's shape is `acc(loc(B, k).f[, amount])`; `wildcard` is refused;
- one permission row of a pair turned into the other field's, so that one field is given twice and the other not at all (144 invariant rows, 288 such `assert` rows).
- Record 0059 item 8 as I read it lists no guard for a local array's conjunct; the guard is the lint's own wording ("alone or under a guard").
- `lint_copy_source_rows` (`:7945`) does not tie the flags row's field: `.d_bool` over an `int` leaf is clean.

**8. note (`lint_duplicate_quantified_clauses`, `scripts/lint_viper.py:10970`).** In 7,875 real files the `len(` cut skips 12,448 length-fact rows and 92 rows that read a field beside a length fact; no skipped row holds `acc(`. 142 (method, row) pairs of doubled length facts exist in real text, which is why the cut is there. The rule reads `requires` and `ensures` only.

**9. note (self-test).** `python3 -B scripts/test_lint_viper.py`: 1,405 tests OK. Rules with no refusing twin on real text:
- `leaf_value`'s literal check (`test_audit_a1_finding_4_a_listed_value_is_a_value_of_the_type` calls `lv.leaf_value` on built strings);
- the two-matrix-member refusal (hand-made text, though real text exists);
- nothing in the self-test lints a two-table unit's `program_start`.

The two edited older tests turn a "clean" pin into "refused" (the enumeration at two ranges) and filter question 380's line out of a hand-built decoy; no "refused" pin was relaxed. `cube_loops.vpr` and `rows_param.vpr` changed in grouping only (6 lines).

**10. note ((E), inherent).** `C+1` or `R+1` written throughout the allocation, the zero fill and every body row is clean in 56 of 70 files: the lint has no source for the C bounds. A nested binder named `j` is accepted (alpha-equivalent).

## What I measured, by checklist point

**1. The boundary.** AST comparison of the two files (`out/fndiff.txt`): ten functions changed, twelve new, none removed.

| Function (`scripts/lint_viper.py`) | Kind | Can it make a refused line clean |
|---|---|---|
| `leaf_value` :1299 | none (a listed value) | no |
| `lint_globals` :2253 | none (which pending facts claim a `program_start` row) | yes: admission (2); it also refuses lines that were clean (finding 2) |
| `array_allocation_problem` :4920, `_row_quantifier` :5608, `row_array_clauses` :5616, `row_array_problem` :5685 | none (trusted clause comparison) | no |
| `aggregate_array_problem` :5056 | none itself; its `leaves` feed `lint_scope_exits` and, through `agg_row_allocs` and `agg_place_problem`, the unedited `index_row_problem` | yes: (E), every row over a shape (ii) array |
| `bound_locals` :7819 | none itself; its result is read by `range_atom_row_problem` (`:9905-9906`) and `lint_copy_source_rows` | yes: admission (1), finding 3 |
| `block_row_problem` :7962 | a guard and amount rule for contract rows | no: nine lines that return a reason |
| `_lint_vpr_once` :11093 | none (calls) | no |
| new: `lint_contract_length_counts`, `lint_body_index_rows`, `lint_body_global_cells`, `lint_integer_range_consistency`, `lint_duplicate_quantified_clauses` | they only call `add` | no |
| new: `agg_lens_nested_parts`, `agg_row_exact`, `_exact`, `_clause_split_exact`, `array_global_fields`, `_count_source_decl`, `_len_member_facts` | helpers of the rows above | through their callers only |

The (E) claim, by experiment:

| Lint | e2e2 (142 files) | regenerated self-test output (3,498 files) | `old[label]` lines |
|---|---|---|---|
| 93761421 | 692 lines, 104 files | 676 lines, 85 files | 30 and 67 |
| d1957893 | 0 | 0 | 0 |
| three-binder branch removed (`X1`), or all three (`X0`) | 692 | 676 | 30 and 67 |
| nested length facts removed (`X2`) | 686 | 607 | 30 and 67 |
| leaf key removed (`X3`) | 998 | 784 | 30 and 67 |

`X0` and `X1` give 93761421's (file, line) sets exactly; mine on e2e2 equals the author's `e0.e2e2.lint` (662 distinct lines); the 85 self-test files are the author's 85. With the leaf key alone removed the loop rows are refused again, so they are tied to the allocation's leaf.

With the admission in place, in-memory mutants of every three-binder body row over a matrix leaf (85 self-test files and 142 e2e2 files, all with a clean base): 59,869 mutants, 57,659 refused, 54,041 at the mutated line. Refused in every case: the member index (whole row, consequent only, trigger only), a member the allocation does not state, each count up, down and `<=`, each lower bound, an extra antecedent conjunct, a regrouped last range, the field `lv`; on kept-flag rows the `old` dropped, another label, plain `old`, negated, another member's flag, the present flag, a negated or foreign or `true` consequent; on range rows the flag dropped, negated or another member's and either bound changed; on kept-value rows another label, plain `old`, `+ 1`, another member, `!=`, a constant; every amount on an invariant row and on an `exhale` row; `wildcard` on an `assert`. Clean: the 2,210 of finding 7. A two-table unit (`ph/h1`) gave the same classes. None of the e2e2 or self-test files used here is a two-table unit.

**2. The admissions.** Findings 2 and 3. For (2) on `scripts/testdata/lint_step/real_five_global_shapes_g2.vpr` (one table): the unmutated file is clean now and had 5 problems before; refused: the group of `gpa` blanked with its facts kept (at 64), its facts blanked, a row of `gq` inside it (at 91), its first row naming `gq`, `k < 2` to `k < 3` on each of the 28 quantified rows of the five groups, `ensures false` in each group, a doubled liveness row. Clean: the groups of `gq` and `gpa` exchanged, and the group of `gm` moved after two others, so the filter admits any group order. The rows it dispatches differently are first rows of a group of `program_start`: full permission, no guard, no kept flag.

**3. The tightenings.** Both lints over the kept `.vpr` of fourteen corpus directories of the lane (34,335 files):
- NEW (clean before, refused now): 61 lines, none on a probe's emitted text: 18 in round A1's older copy of the two hand-written fixtures `cube_loops.vpr` (15) and `rows_param.vpr` (3), 43 in round A2's own regrouped mutants (`build/audit-A2/lint/regroup/`).
- GONE: 7,595 lines. Each returns under exactly one ablation: 7,563 with (E) removed, 22 with admission (1) removed (6 in `audit-E3a`, 16 in `audit-E3b`), 10 with admission (2) removed (`G2.cpp`, two copies). None unexplained.
- My probes of accepted programs that the new rules might have refused stay clean: a `char` and an enumeration cell with a user-written range (`pc/c1`, `pc/c2`), `signed char`, `long long` and `unsigned char` ranges (`pc/c6`), structures reached only through pointer parameters (`pc/c4`; their `alloc_struct_*` is emitted, so question 380's rule is live there). A doubled `reads` or `reads_range` atom is rejected by the encoder (`pc/c3`, `pc/c5`).

**4. (E)'s allocation rule.** Against record 0064 item 13 ("Layout", "The trusted allocation") and `scripts/testdata/part_e/real_wmat_c_loop_kept.vpr:29-40`: the rule asks for the record's text (the cell at the member's own index, one quantifier per receiver and field over three bound variables, each pair once, the nested length fact under `forall k1` with a binder not free in the slot). Multi-line mutants on 68 real files (e2e2, the self-test output, `pd/`): 1,282 in twenty classes, of which seventeen (1,072 mutants) are refused in every case and three are finding 10. Refused: members exchanged throughout the allocation alone or with its zero fill, only the rows' members exchanged, `C+1` or `R+1` in the allocation alone or with the zero fill, R and C exchanged, the member length and nested range raised together, `C+1` in two of three rows, the `!flag` row exchanged with the zero fill's flag row or stating the flag set, the value permission twice, a two-binder row for one field of the matrix leaf, the nested fact at another member, `ensures false`. Accepted programs with a scalar array member of the same count as a row or as the row count (`pd/d1`, `pd/d2`), bounds of 1 (`pd/d4`), one element (`pd/d5`), `long`, enumeration and pointer matrices (`pd/d6`) lint clean.

**5. (G).** Finding 4. Closed where its author says.

**6. The self-test.** Finding 9.

## Reproduced
- Lane state; the self-test output regenerated (3,498 lowering cases, 571 rejection cases, 0 problems); `test_lint_viper.py` 1,405 OK.
- The author's numbers 692 / 676 / 0 / 0, the 97 `old[label]` lines, the 22 lines of admission (1) and their one kind, the 5 lines of `G2.cpp`, "NEW 0" on real text of the lane's corpora.
- 73 `cerastes verify` runs of 37 probe files of mine, with verdicts as stated.

## Not reproduced
- The j1 regeneration (7,491 files; it is in lane `work`), the authors' 3,165 + 11,279 mutants, the 1,224 cube mutants, the ten weakening checks.
- `run_tests.py`, `--check-headers`, `test_run_tests.py`, `check.sh`, `format.sh`, anything on macOS.
- Any fix: the changes suggested in findings 1 and 3 are untested.

## Read, and not read
- `scripts/lint_viper.py`: the whole diff; in full `aggregate_array_problem` and its helpers (4960-5230), `lint_array_allocations` and `lint_scope_exits` (5236-5365), `agg_row_allocs` and `agg_place_problem` (5885-5924), `index_row_problem` (6124-6213), `split_guard`, `range_atom_row_problem` (7637-7712), `bound_locals` and `lint_copy_source_rows` (7776-7950), `lint_globals` 2196-2345, `lint_vpr` and `_receiver_of_line`. Nothing else of its 11,653 lines.
- `scripts/test_lint_viper.py`: the diff's removed lines and three hunks, and the index of `LintStepTaskCTests`. Not the bodies of the new tests.
- Fixtures: `real_wmat_c_loop_kept.vpr` in full, `real_gelem_copy_global_source.vpr` 28-130, `real_five_global_shapes_g2.vpr` 58-100. Not the others, not the `.map` files.
- Records: 0064 item 13 lines 1122-1165 and 1196-1222; 0059 items 7 and 8. Not 0064 item 17, not the handoff's questions (taken from the briefing and reports 6 and 7).
- No file under `src/`.

## Disclosures
- On the Mac: reads (`git diff`, `git show`, `grep`, `sed`, `awk`, `ls`), scratch files in the session scratchpad, and tar over ssh to ship them. Three `python3` runs there edited or syntax-checked my own scratch tools, and one `sed -i` corrected six figures in my own saved report; no project tool ran.
- In the lane: a failed `git show b4c4966a` (the object is not in the lane) left two empty files under `build/audit-L3/C8/scripts/`, overwritten a minute later by copies shipped from the Mac. `test_lint_viper.py` ran with `-B` from the lane's tree; no file under `scripts/` is newer than my first tool. Nothing was deleted, nothing was written outside `build/audit-L3/`, no permission was denied, and no process of mine remains in the container. The advisor was consulted twice.

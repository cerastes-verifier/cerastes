<!-- Audit round H5 (the lint's last 30 changed lines), saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-j6 8017165c -->

# Audit round H5 (the 30-line lint diff): snapshot 8017165c against refs/tmp/e1e2e-tm-l3a

## Verdicts
- **H(3): stands with a change.** The real text is clean and every corpus line that became clean is a one-row matrix's row. But the admission is wider than stated: a one-row fact also clears a two-binder row over a block of length 1 that is not a matrix's rows block (finding 1). A one-line change, tested in a scratch copy, closes it.
- **H(2): stands.** It only tightens: 0 of 30,516 mutants that the old lint refused are clean now, and no real file is newly refused. The relaxation reopens nothing I could generate.
- Neither finding stops `check.sh`: no real file is newly refused.

File under audit: `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/scripts/lint_viper.py` (sha256 `494aee04…`, identical in the lane). "Old" is tm-l3a's lint (sha256 `90c8cda2…`, the lane's `build/audit-C4/C4/scripts/lint_viper.py`).

## Findings

**1. should fix (H(3), `scripts/lint_viper.py:6286`; the admission is wider than its account).** The new line adds R to `lens` but does not add the block to `tied`. The R >= 2 path at `:6278-6280` adds both. So at R = 1 the receiver-and-field tie is not applied.
- **(a) On the real text** (`build/audit-C4/ph/h3c_rowparam_r1_only.c`, both modes). This row, added to `requires` or `ensures`, is clean under the new lint and was refused by the old one:

      forall k: Int, j: Int :: { loc(member(loc(block_of(p_a__0), k), 0), j) } ((<range of k>) && ((0 <= j) && (j < 1))) ==> acc(loc(member(loc(block_of(p_a__0), k), 0), j).v_int)

  The same holds for `acc(... .d_int)` and for the flag row `... .d_int`. With the file restated at R = 2 the same row is refused under both lints ("the row over the array member 0 … is of the field `v_int`, not that of the allocation's own array member `None`").
- **(b) The wrong block, which is your question.** Yes, it can be satisfied by the wrong block, with a two-line mutant. In three real ranges of structures whose member 0 is a scalar (`scripts/testdata/part_e/real_scopy_range.vpr:72`, `real_srange_call_forward.vpr:52`, `real_srange_code_rw.vpr:52`):
  - A bare `len == 1` plus the two-binder row is refused under old and new, as the author says.
  - The length-facts clause given a one-row nested fact at member 0 is clean under old and new. This part is older than the diff: `range_lens_members` takes a nested fact for any element.
  - With that fact, the two-binder row `acc(loc(member(<slot>, 0), j).v_int)`, `j < 1`, is clean under new and refused under old.
  - At `j = 0` that is the cell whose value permission the leaf row of the same `requires` already states, so by the text the permission is stated twice. I did not run Silicon on it.
- **(c) A bodiless method.** With the body of `f_w13__0` removed in memory, the added `ensures` row is not refused under new. Only the missing `trusted-contract` tag is reported.
- **Tested change:** one line after `:6286`, `tied.setdefault(key, set()).add(_block_key(ir, 0, nkey[0]))` (scratch copy `build/audit-H5/fix/`).
  - h3c stays clean.
  - Refused again: every acc and flag row of (a), which are the rows the R = 2 `tied` rule refuses, and every row of (b) and (c).
  - Its output is identical to the new lint's on 4,553 real files (C4 `ph pe pf pg`, L3 `ph pf pg pd pa e2e2`, A2 `pa`, `scripts/testdata`, `audit-E3b`).
  - Limit: the field it compares is the unit's type-keyed `_SCALAR_ARRAY_FIELDS`, the known residue.
- The body site (`:10954`) has no `tied` rule at any R. The added `assert` row is clean at R = 2 under old and new as well, so nothing differs there.
- Boundary: no amount rule's text changed, but (b) admits a doubled value permission through the count table. That is for the owner's reading of question 357.

**2. note (H(3); older).** The fact stating 2, or the nested fact deleted, at the body's own `assert` of the fact (h3c line 74) is clean under both lints. This is C4's finding 5 class. At the `requires` (38) and `ensures` (48) both are refused.

**3. note (H(2); older, not closed by the diff, not caused by the relaxation; `scripts/lint_viper.py:1599-1610`).** The rule reads the top implication only. `A ==> (G ==> (B && C))` regrouped to `A ==> ((G ==> B) && C)` is clean in 7 of 151 cases under old, new and a strict copy.
- Five are body invariants in hand-written fixtures (`scripts/testdata/part_d/emitted_written_kept.vpr:92`, `emitted_written_twice.vpr:141`, `written_owns_cell_less.vpr:101`, two more).
- Two are the contract of a method with a body: `build/audit-L3/vir/e1e2d_marker_ref_to_uninit_array_member.vpr:58` (`requires`) and `:75` (`ensures`).
- The seven are spread over invariants and a method's contract; in the three I opened the row is the type's range under the flag, `d_int ==> (lo <= v && v <= hi)`.
- None is in a trusted bodiless method.

**4. note (H(2), the relaxation, `:1608-1610`).**
- `X ==> (Y ==> C)` written `X ==> Y ==> C` is accepted where it was before and means the same (right-associative).
- The curried `(X) ==> (Y ==> C)` in place of `(X && Y) ==> C` is refused under all three lints for both clause sets (other tokens); it is equivalent anyway.
- The one form three pieces let past the shape test is `A ==> B && G ==> C`, which means `A ==> ((B && G) ==> C)`. It has the same normalized `cons` as `A ==> (B && (G ==> C))`; `raw` differs. All 245 such mutants of real rows are refused under old, new and strict.
- 0 of 9,053 real rows have three or more top-level pieces, so the relaxation serves only the hand-written test.
- A strict `== 2` refuses 8 same-meaning rewritings more (71 against 79 clean of 155). I did not run it over the corpora.

**5. note (still open, as the author lists).** `copy_arr_*` 780 of 780 regrouped mutants clean. `alloc_struct_*` 1,722 of 4,662 (R1; 4,662 before) and 0 of 200 (R3; 200 before). The diff closes part of `alloc_struct_*` as a side effect of `parse_block_row`.

## What I measured

**Corpora, old against new** (44,125 `.vpr` files: the lane's `build/audit-{A1,A2,C1,C2,C2b,C4,D1,D2,D2b,E1,E2a,E3a,E3b,L3,S4,S5}`, `build/vir-selftest`, `scripts/testdata`). Old: 2,422 problem lines in 660 files. New: 2,380 in 658. No lint exception.
- **Newly refused: 6 lines, none on real text.** One in `build/audit-L3/sil/ps_acc_row_R1.vpr` (line 74) and five in `build/audit-L3/sil/alloc_arr_struct_lens_R1.vpr` (line 30 and the rows that follow from it). Both of L3's Silicon-flipping mutants are refused; `sil/base.vpr` is clean under both.
- **Newly clean: 48 lines, 12 in each of four files.** Each is "the row ranges `j` over `0 <= j && j < 1` …" on the rows of `w13(int a[][1][3], int n)`:
  - `build/audit-C4/ph/h3c_rowparam_r1_only.c.c23.vpr` and `.c++20.vpr`, and the fixture `scripts/testdata/lint_step/real_rowparam_one_row.vpr` (byte-identical to the c23 probe): lines 39-42, 49-52, 71, 72, 75, 76.
  - `build/audit-C4/ph/h3_rowparam_r1_c1.c.c23.vpr`: lines 83-86, 93-96, 115, 116, 119, 120.
  - None is in an earlier round's kept mutant.
- The author's six counts are reproduced under both lints (E1 363, E2a 321, E3a 32, E3b 612, S4 224, S5 8), with no line differing.

**H(3) mutants** (h3c, both modes; old base 12 problems, new base 0). Refused under new:

| Mutant | Result |
|---|---|
| Fact stating 2 at 38 or 48 | refused; the four rows of that clause kind reported |
| Fact stating 2 at all three fact lines | 18 problems |
| Only `k1 < 2`, or only the plain `== 2` | refused |
| `j < 2` on each of the 12 rows alone, and on all | refused at that row |
| A row at member 1 of the slot (each row, and all) | refused |
| A row at member 1 of the row slot | refused |
| Fact at member 1, alone or with the rows | refused |
| Nested fact deleted, bare `len == 1` kept (38, 48, all) | refused |
| Nested fact without the plain `len` | refused |
| Another first range | refused |
| `l < 4` under C = 3, and C = 4 under `l < 3` | refused |

Not refused: finding 1's rows and finding 2's line 74.

By the source the nested fact is member 0 only (`nested_row_length_fact`), so R lands on the block the fact names. What widened is the row shape, not the key.

**H(2), L3's battery** (its `tools/regroup2.py` unchanged, `ONETABLE=1`; 3,776 clean-base one-table files, a superset of L3's set):

| Clause set | Regrouping | Clean, old | Clean, new |
|---|---|---|---|
| `program_start`, one-binder rows | R1 | 1,049 of 1,149 | 0 |
| | R3 | 140 of 140 | 0 |
| `program_start`, two-binder rows | R1, R3 | 0 of 577, 0 of 12 | 0 |
| `alloc_arr_struct_*` | R1 | 162 of 2,716 | 0 |
| | R3 | 161 of 381 | 0 |
| `alloc_struct_*` | R1 | 4,662 of 4,662 | 1,722 |
| | R3 | 200 of 200 | 0 |
| `copy_arr_*` | R1 | 780 of 780 | 780 |

The other allocation and zero-fill kinds are 0 under both. Of L3's own listed clean lines, 0 are clean under new for the two clause sets.

**H(2), is the tightening monotone** (my tool `build/audit-H5/tools/h2x.py`; 878 clean-base files, 9,053 quantified rows de-duplicated by shape, every method kind and keyword; 30,516 mutants).
- Mutations: both regroupings, the upper bound raised by one, each regrouping with the bound raised, and the three consequent forms of findings 3 and 4.
- Refused by old and clean under new: **0** in every class. Bound-plus-regroup: 0 clean of 10,568 under new.
- Closed by the diff across all kinds: 1,628 R1 and 317 R3 mutants. That includes the `requires`/`ensures` of methods with a body (R1 241 and R3 73 in set A).
- By the diff both parsers return None on a superset of before.

**Hand-made rows** on `sil/base.vpr` line 74 and line 34. R1, also wrapped in one more pair of parentheses, and R3 are refused under new. Both curried forms, an implication in the antecedent, `true ==> acc` and a doubled trigger are refused under all three. The emitted row with no parentheses at all is clean under all three (same meaning).

**The diff's tests.** `python3 -B scripts/test_lint_viper.py AuditL3RegroupTests AuditC4OneRowTests`: 8 tests OK.

**Boundary, by the diff.** The hunks are in `parse_block_row` (`:1185`), `one_top_implication` (new, `:1599`), `parse_slot_row` (`:1617`), `aggregate_array_problem` (`:5152`), `lint_index_length_facts` (`:6282-6286`) and `lint_body_index_rows` (`:10952-10954`). No amount, guard or kept-flag function's body changes. The two parsers are shared by such rules (`block_row_problem` with `perm_formals`, `carrier_row_problem`, `written_part_kept`, the `wea_` flag snapshots, `_guard_set`); the 0-of-30,516 figure is the evidence there. Finding 1 (b) is the one place where a count admission has an amount consequence.

## Not reproduced, not done, not read
- **L3's 460 of 491 and 32 of 639:** not reproduced on its set (its file list is not kept and its lint is older). Of its listed clean lines, 362 of 460, 59 of 82, 30 of 32 and 30 of 32 are clean under tm-l3a's lint in my run.
- **Not run:** the author's j5 regeneration (7,577 files) and self-test output (3,631 files), which are in other lanes; `test_lint_viper.py` in full; `run_tests.py`; `check.sh`; Silicon on anything (L3's two `.sil` records taken as they stand).
- **Not mutated:** rows under a guard (`G ==> forall …`); rows beyond the first 40 distinct shapes of a file; the nested length facts of `alloc_arr_struct_*` apart from the 129 paren-drop mutants (all refused).
- **Finding 1 (c)** is an in-memory approximation of a declared function's text, not a real probe.
- **Not read:** the bodies of the new tests; the `.map` fixture; record 0064. Of the roughly 50 call sites of the two parsers I read eight in context.

## Disclosures
- **Time:** about 75 minutes against the aim of 25.
- **Mac:** reads only, plus tool files in the session scratchpad and one `ast.parse` of my own tool.
- **Lane writes:** only under `build/audit-H5/` (`old/ new/ fix/ strict/` lint copies, `tools/`, `out/`, `out2/`). `git status` is empty, HEAD 8017165c, no process of mine remains.
- **Temp files:** two of my own, `/tmp/h5.o` and `/tmp/h5.n`, were written and removed in the container.
- **Invalid first run:** my first corpus run used lint copies without `internal/decisions` beside them, so every file had extra lines. I stopped it; its `out/old.*.lint` and `out/new.*.lint` are invalid. `out2/` is the valid run.
- **`pkill`:** my first pattern matched my own shell and killed that command. The second stopped only my own `corp.sh` and its workers.
- No permission was denied. The advisor was consulted twice.
- **Evidence, in the lane under `build/audit-H5/out/`:** `h3mut.txt`, `h3tied.txt`, `h3more.txt`, `regroup2.{old,new}.txt`, `h2x.{A,B}.txt`, `h2hand.txt`, `fixcheck.*`; and `out2/{NEW,GONE}.*.txt`.

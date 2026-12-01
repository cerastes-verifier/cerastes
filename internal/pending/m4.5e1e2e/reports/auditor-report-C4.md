<!-- Audit round C4 (the closing short read), saved by the orchestrator from the auditor's hand-back (2026-12-01); snapshot refs/tmp/e1e2e-j5 696e2b0f -->

# Audit round C4 (closing short read): snapshot 696e2b0f, lane `audit`

No wrong program verified. No internal error (exit 3) in 152 verify runs. No depth-3 form in a closed position reached Silicon. No built form that I tried is newly rejected. L3's blocking finding 1 is closed as it was stated; one residual of the per-table design is finding 1 below, and it is older than this diff.

Everything ran in lane `audit` (HEAD 696e2b0f; `git status --short` empty before and after), under `matt@clang4.cpp.al:~/cerastes-e1e2/audit/build/audit-C4/` (container `/work/cerastes/build/audit-C4/`, 86M). This report is saved there as `report-C4.md`. Repository paths below are under `/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e-audit/`; `pe/`, `pv/`, `pw/`, `px/`, `pg/`, `ph/`, `pt/`, `pf/`, `reg/`, `sil/`, `tools/`, `out/`, `C4x/` are directories of the lane's `build/audit-C4/`.

## Verdicts

- **(E) gate split: holds.** 23 files (42 runs) at closed positions are rejected with the gate's own text at the C line. 14 more files were stopped earlier by an older rule. The controls at the open positions verify and their twins fail.
- **(E) message fix: text only, and it works.** `row_base` has one write (`src/backend/encode.cpp:2038`) and one read (`:2180`). The read guards only assignments to `m->c_text`, made after `b_.elem_addr` built the address (`:2171`).
- **(V): holds.** The diff is texts, one early return inside a branch that already refused (`src/vir/check.cpp:656`), and the backstop (`:1708`), which refuses only what the encoder rejects first. Self-test: 3631 lowering cases, 586 rejection cases, 0 problems; the 13 `e1e2f_mrows_*` cases pass under Silicon. The claim about mutant m1 was not reproduced.
- **(L) fix of L3's finding 1: closed.** A silent run no longer clears a `program_start` group it did not read. Not covered: a group restated consistently with the other table's count (finding 1).

## Findings

**1. should fix (lint; older than this diff; no verifier defect shown).** In a two-table unit, a trusted group stated wholly with the other table's count lints clean.
- Where: `scripts/lint_viper.py:11158-11160` (`clear`, `if clear: continue`) and `:11169-11170` (`if 0 in counts: continue`).
- Since when: the same result under the lints of b4c4966a (Commit 8) and d1957893, so it came with the per-table runs.
- Program (`pt/t1_zero_sarr_two_tables.c`, verifies):

      struct Q { int n; int a[2]; };
      struct R { int n; int a[5]; };
      static struct Q gq[2];
      static int x = 7;
      int main(void) { struct R r = {1, {1, 2, 3, 4, 5}}; CERASTES_CHECK(gq[1].a[1] == 0 && x == 7 && r.a[4] == 5); return 0; }

- Mutant: five rows of `program_start` changed from 2 to 5 (lines 55, 59, 60, 61, 63):

      ensures forall k: Int :: { loc(GB_gq__0(), k) } ((0 <= k) && (k < 2)) ==> ((len(member(loc(GB_gq__0(), k), 0)) == 1) && (len(member(loc(GB_gq__0(), k), 1)) == 5))
      ensures forall k: Int, j: Int :: { loc(member(loc(GB_gq__0(), k), 1), j) } (((0 <= k) && (k < 2)) && ((0 <= j) && (j < 5))) ==> acc(loc(member(loc(GB_gq__0(), k), 1), j).v_int)
      (the same `(j < 5)` in the `.d_int` permission row, the flags row and the `.v_int == 0` row)

- Lint: 0 problems. One-table control (`pt/t1c_zero_sarr_control.c`): 2 problems. With 3, which no table states: refused in both.
- The same outside `program_start`: in `pt/t2_decls_two_tables.c` the declared `void dq(struct Q *p, int n)` with `owns_range(p, n)` in `requires` and `ensures`, its 13 rows restated with 5: 0 problems. Q-only control (`pt/t2q_decls_q_only.c`): 15 problems.
- Effect if a lowering ever emitted it: `program_start` or a declared contract would grant five cells where the C object has two, and nothing else checks a bodiless method.
- My earlier attempt on a global with listed values (`pf/f1`) was refused at a value row, so the residual shows only on zero-filled or unknown-value groups, or with the value rows restated too.

**2. should fix (stops `check.sh` at the snapshot; the owner's decision).** `tests/memory/negative/matrix_reject_slice4_staging.c:2` expects `rejected cerastes-unsupported_type @ L25`. The file verifies: exit 0 in both modes, 24 s each (`reg/`).
- L25 is `int row3(int a[][2][3], int n)`, a row parameter, an open position. This is A3's finding 1, unchanged in the snapshot.
- The session worktree deletes the file after the snapshot (`git status`: ` D`). I saw no owner approval for retiring it.

**3. should fix (lint, G3; fail closed).** A matrix-row parameter whose matrix has one row verifies, and its real Viper is refused.
- Program (`ph/h3c_rowparam_r1_only.c`, exit 0 in both modes):

      void w13(int a[][1][3], int n)
          CERASTES_REQUIRES(n >= 2 && cerastes_owns_range(a, n))
          CERASTES_ENSURES(cerastes_owns_range(a, n) && a[1][0][2] == 9)
      { a[1][0][2] = 9; }

- Lint: 12 problems (lines 83-86, 93-96, 115, 116, 119, 120), each "the row ranges `j` over `0 <= j && j < 1`, which no length fact of this `requires` states for the block `member(<place>, 0)` it indexes".
- Cause: `scripts/lint_viper.py:6262` and `:10931`, `if len(lkey) == 1 and lcount != 1:`. With that condition dropped in a scratch copy (`C4x/`) the file is clean and `ph/h1`, `ph/h2` stay clean. That is a diagnosis, not a tested repair.
- One column (`int b[][3][1]`, `ph/h3b`) is clean. I found no file with a one-row matrix parameter in the worktree's `tests/memory`.

**4. should fix (lint; fail closed; L3's finding 2 stands, and its author lists it).** Verifying programs with two global arrays of structures of two element types are refused: `build/audit-L3/pe/` e1, e2, e7 five lines each, e6 three.

**5. note (lint, G3: the class of accepted mutants).** Every accepted single-line mutant is an `assert` row in a method with a body.
- Counts: `ph/h2` 68 of 704, `pe/t01` 8 of 648, `ph/h3b` 18 of 392. In `requires`, `ensures`, `exhale` and bodiless methods: 0.
- Operators accepted: an inner bound plus or minus one, R and C swapped, the nested length plus or minus one. A member index moved: never. So a range row with inner counts that are not the length fact's passes only as an `assert`; a length fact at the wrong member does not pass.
- The class is one row wider than the author's sentence: the end-of-body `assert` of the two-level length fact over the parameter is in it (`ph/h2` line 132, `pe/t01` lines 83 and 147, `ph/h3b` line 96).
- Behind the call rows stands Silicon: with the five call-site rows of `ph/h5` made `assert true` (`sil/h5_call_rows_true.vpr`), Silicon reports "The precondition of method f_wr__0 might not hold".
- Behind the end-of-body row stands the method's `ensures`, by reading only.
- This does not extend to other `assert` rows: A3 showed a sequencing row made `assert true` verifies.

**6. note (E).** The closed positions do not all carry `unsupported_type`, as the comment at `src/backend/encode.cpp:10504-10505` says. Member is `unsupported_declaration`; StructRange is `unsupported_annotation` or `unsupported_expression`; Static and Literal are `unsupported_type`. The worktree's new pins register the tags I measured.

**7. note (V).** `scripts/check.sh:104` still says `VIR_CASES_MIN=3351`; the self-test states 3631.

**8. note (V).** The backstop cannot be reached from C: the encoder rejects first with `unsupported_annotation` (`pv/v04`, `pv/v04b`, `pw/w03`). Its pins are the four self-test cases `e1e2f_rej_mprange_guarded*`. Five rejection cases were added since il110, not four; the fifth is `e1e2f_rej_wmat_contract_read_through_a_pointer`.

**9. note (lint; not of this diff; not a two-table effect).** In the declared function `dq` (bodiless method `f_dq__0`), 97 of 180 single-line mutants of its contract rows are clean, and the same 97 of 180 in the Q-only control.
- All are whole-row replacements: `requires` or `ensures` `false`, `true`, `row || true`, and a repeated pure row.
- `ensures false` in place of any `ensures` row is clean, the quantified permission rows included (`pt/t2q` lines 83 to 91).
- Every count, bound, lower-bound and field mutant is refused.
- I did not check whether the position map could tie such a row to its C clause.

## What I reproduced

**(E) gate split.** By reading: `array_vtype` has seven call sites.
- `:580` RowParam, `:725` the recursion, `:1098` Static, `:17937` Literal, `:29396` Member.
- `:1045` (`array_type_reason`, computed types) and `:21664` (automatic locals) take the default, Local.
- `static` locals leave the declaration loop for `static_local_decl` and `global_vtype` before `:21664`.
- No `kOpenDepth3` or `kOpenIndexDepth` reference survives.

| Group | Files | Outcome |
|---|---|---|
| Closed position, the gate's text | `pe/` e01, e02, e03, e04, e05, e06, e08, e09, e10, e10b, e12, e13, e14, e15, e15b, e18, e21, e29, e36, e41; `px/` x53, x56; `pv/` v05 | exit 2 at the C line, 42 runs |
| Stopped earlier by an older rule | e07, e42, e43 (a struct in a block); e11, x55 (the array-of-structures declarator rule); e16 (matrix of structures); e19, e20 (depth 4); e38 (`owning`); e39, e40 (EDG #1835); x50, x51, x52 (pointer to an array) | exit 2 |
| Open-position controls | e23, e31 exit 0; e26, t01, x54 twins fail at the right lines; `pw/w04` exit 0 with `pw/w05` twins failing | as expected |

- Forms tried at closed positions: a `static` local cube and `static struct W v[2]`; a global through a full typedef, a partial typedef, `typeof` and `decltype`; `extern`; a file `static`; a cube member, through a typedef too; a member `struct W v[2]`; both compound literals; `q[1].m[1][2]` through a local pointer into an open local array; `owns_range` over `struct W`, with and without a guard; `struct W a[2]` as a parameter.
- `pe/e24` is uninformative: my probe left a cell unwritten.
- Against the lowering owner's table of 19 forms, my probes cover forms 1 to 4, 6 in part, 7 to 9 and question 397; not 5 and 10 to 19.

**(E) `param_range`.** `encode.cpp:15664` is now true for every guarded range atom on a non-global root (it was constant false at edg3). By reading, the body rejects only a pointee that is an array of arrays or a structure of the Part E shape. The (V) probes below confirm it.

**(E) message fix.** `pe/m01` prints "writes `a[i][0][0]`", "writes `a[0][0][l]`, whose third index may be outside `a[0][0]`" and "writes `a[0][j][0]`, whose second index may be outside `a[0]`". Every use of `c_text` I found in `src/vir` selects a message or tests emptiness or a leading `&`.

**(V).**
- `pw/w06` (`z == 0 || owns_range(b, n)` with `int b[][3]`, with a caller): exit 0 in both modes.
- `pv/v02` (structures without an array member) and `pv/v03` (`struct Q { int n; int a[3]; }`): exit 0.
- Their unguarded-write twins fail (`lifetime` and `null-dereference` at the write).
- `element_arrays_direct_scalars` (`check.cpp:626`) is true for a structure with no array and for one with an array of scalars.
- The range atom's own type rule (`:2046`) already refuses what the backstop's structure half refuses.
- `run_tests.py` on the 13 `e1e2f_mrows_*.vpr`: 13 passed, 0 failed, 0 skipped.

**(L) L1.**
- L3's own mutants on `pf/f1` (two tables) and `pf/f2` (control), Viper regenerated with this build (the c23 text is byte-identical to the one L3 used): `ensures false` is refused at line 80 and at 69. A second row of `x`, `false &&`, `|| true`, `k < 5` on the three rows of `plain`, and `v` to `d` are all refused in both.
- Initial values (7 to 8, the values of `plain`) are clean in both, as under every earlier lint.
- `ensures false` in every `program_start` row of the 126 base-clean files among the 130 where L3 found 1,841 clean mutants: 2,349 mutants, 0 clean. The other 4 files are the `q_q31` pair, refused at base by L2.
- 815 single-line mutants of `program_start` rows in five two-table layouts (`pg/` g1, g2, g4, g5 and `pf/f1`: the array of structures first, middle and last, a structure global, a matrix global) against one-table controls with identical `program_start` text: 0 silenced. 11 are clean in both, all initial values.
- The header and `decreases _` have the empty receiver, so the receiver-less group spans the whole method. `program_start` is clean only when one table's run reads all of it without a problem; findings 1 and 4 follow from that.
- Outside `program_start`, single-line mutants of the trusted allocations in two-table units: `pg/g1` 82, `pt/t2` 204, 0 clean, as in the controls.

**(L) L2.** L3's grafts on `pa/a4`: 22 of 22 refused. On `pa/a1` the real flags row is refused at line 116 and all 34 mutants are refused. In the 20 files of the 22 corpus lines, the lint refuses exactly those 22 lines more than d1957893 and none fewer.

**(L) G2.** `ph/h1` (`struct T { int m1[2][3]; int k; int m2[3][2]; }`, C only) verifies with its twin failing; lint base clean; 732 mutants of matrix-leaf rows, 0 clean.

## Not reproduced, not done, not read

- Mutant m1 ("nine of 13"): not rebuilt. The 13 cases exist, are emitted and pass.
- The author's "440 of 5,760": not re-run; my own batteries are in finding 5.
- No whole-corpus re-lint, so "exactly the 22 lines" holds for those 20 files only.
- For G2, the equal-shape pair of two matrix members and L3's `mutalloc.py` were not run.
- A first `ensures false` sweep over `build/audit-E3a` and `build/audit-E3b` timed out at 540 s with no output; the 130-file run replaced it.
- `scripts/test_lint_viper.py` was neither read nor run. `check.sh` was not run. The worktree's untracked tests were not run; I read the `expect:` lines of four of them.
- Not read: edg-backend reports 10 and 12; il-analyst reports 6 to 8 beyond the table of 19 forms; the bodies of the new self-test cases beyond the sequenced builder; test-mutator report 10 beyond its sections 3, 4 and 7.

## Disclosures

- `run_tests.py` ran once in the lane, on 13 files of `build/audit-C4/vir`.
- My first two runs of L3's tools gave false refusals, because the lint copy could not reach `internal/decisions`; they are not used.
- Two batteries were vacuous and are not cited: the mutants of `ph/h3` (base unclean) and `tools/tt.py` for `assert` and `exhale` rows.
- On the Mac I ran reads only, and wrote two scratch files of probe output: `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/c4_pe_out.txt` and `/private/tmp/claude-501/-Users-mattborland-Documents-cerastes-cerastes/b67ed688-9281-42b6-bd22-6fb155e8c923/scratchpad/c4_g3_ops.txt`.
- Nothing was written to the repository, nothing deleted, and no permission was denied. Nothing ran in lanes `il` or `edg`.
- The advisor was consulted at the start and before this report.

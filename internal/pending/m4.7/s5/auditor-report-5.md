# Re-read R3 (M4.7 s5, Commit 6b at `refs/tmp/m4.7-s5-k1` = 32067bc5) — auditor report 5

**Verdict: no wrong program verified on frozen k1. Blocking list: empty.** Two should-fix items (both fail-closed or defence-in-depth), one test gap, notes.

**Report file not written.** My role forbids writing into the repository, so `$S/auditor-report-5.md` and `$S/audit-r3/` do not exist; this hand-back is the report. Probes, kept Viper, mutants and outputs are in `/tmp/claude-1000/s/390942999864/scratchpad/audit-r3/` (`src/`, `out/`, `lint/`, `sil/`, `res*.txt`, `run.sh`); a reboot can clear it. Nothing written under `$W`; no process of mine is left. Elapsed about 19 minutes (16:05Z to 16:24Z).

Object: `$S/frozen/k1/cerastes` and `cerastes-fe` (sha256 equal to `SHA256SUMS`), `$S/k1-wt` at 32067bc5 [R]. Every verifier, lint and Silicon run went through `$S/tools/memrun`, one at a time.

## Should fix

**F1. Audit K's S1 is fixed only for ranges over a pointer parameter; the whole-array atom of a mutable global table still loses its values (fail-closed, both modes).** [R]
- Reproducer `/tmp/claude-1000/s/390942999864/scratchpad/audit-r3/src/g1_global_whole_two_lends.c`: `static unop gt[2] = {inc, dec};`, `rdg(void)` with `requires`/`ensures` `cerastes_reads(gt)`, and in `main`: `int r = (rdg() == 1) == (rdg() == 2); CERASTES_CHECK(gt[1] == dec);`.
- Frozen k1, C23 and C++20: `g1_global_whole_two_lends.c:18: error: check: this `check` may not hold`, exit 1. Frozen c6 gives the same, so it predates 6b.
- Controls (C23 only): one lend (`g2`) verified; two lends as two statements (`g3`) verified; the integer twin with two lends in one expression (`g4`) verified.
- Cause: the emitter leaves this form out by `!site_array(site)` at `$S/k1-wt/src/vir/lower.cpp:12999`, and the lint's `_fn_read_root` returns None for a whole global array. Adding the row by hand to `rdg`'s `ensures` in the kept Viper makes Silicon verify it (`sil/g1_orig.vpr` 1 error, `sil/g1_readrow.vpr` "finished verification successfully"; Silicon's default options, not the driver's).
- It shows to the user as a false `check` error, not as an internal check. Decision for you: extend the row and the lint shape to this form, or pin it as a known limit with a test. The commit message's "a caller that lent one table twice in one expression lost its values" holds for parameter ranges only.

**F2. The lint's step does not identify the guard of the read row positively: a top-level `?:` in the guard position makes the masked clause a statement, and the lint is silent.** [R]
- Mutant `lint/m6/d04_ternary_guard_all_four.vpr`: on the four `ensures` rows of a guarded atom (the two `acc`, the flag, the read row), the guard `(!(((p_b__1 == 0) ? 1 : 0) != 0)) ==> (` replaced by `(p_b__1 == 0) ? (p_b__1 == 7) : (true) ==> (`. Lint: 0 problems.
- Silicon reads `A ? B : C ==> D` as `A ? B : (C ==> D)`: `sil/prec.vpr`, "Postcondition of m might not hold. Assertion (b == 0 ? b == 7 : true ==> true)". So each of the four clauses states `b == 0 ==> b == 7`, and the read row's line is replaced by `ensures true` before any other rule reads it.
- Where: `_FN_READ_FLAG_RE` in `scripts/lint_viper.py`, the group `(?P<guard>\(.*\) ==> \()?` (step2.diff, hunk at +24838). Part of it is older: with that guard on the flag row and the read row only (`d05`), the lint reports line 377 only, so the older rules take the guard on a flag row too.
- Not reachable from today's emitter [I: every guard I saw is printed as one parenthesized operand of `==>`]. It matters for a trusted method, where what is written is assumed.

**F3. Three printed forms of the row have no end-to-end test.** [R]
- Of the 66 read rows in k1's regenerated corpus, 0 are guarded, 0 have three binders (a matrix), 0 stand in a `fnptr_ext_*` or `fnptr_call_*` method; they are only in the lint's test data.
- I ran two of them: a contract type over a range of structures with function-pointer members, guarded (`t3`, both modes) and plain (`t4`, C23), each called twice in one expression. Both verify; the wrong twins fail `check` at their line 24. The matrix form I did not run.

## Point 1: the read row

- **Tautology in every form** [R]. `lower.cpp:12996-13009`: one `E value` is both operands of `==`; `range_quant` (`lower.cpp:6176`) gets the same root, count, offset, path and cell counts as the leaf's `acc` rows, so binders, trigger and bounds are theirs.
- **Corpus comparison** [R]. `$S/c6/vpr` against `$S/k1/vpr`: 14,866 common files, 36 differ (18 tests, two modes each), each by exactly one inserted line of the strict shape `ensures forall … ==> (R.v_fn_K == R.v_fn_K)`; 60 files are new.
- **Absent where it must not be** [R]. In all 14,926 k1 files there are 66 such rows: every one in an `ensures` of an `f_*__N` method, directly after `acc(R.v, amt_j)`, `acc(R.d, amt_j)` and the flag row of the same cell, root a `p_*` formal. None in a `requires`, `invariant`, `assert`, `__wf` method, `program_start`, an `owns` atom or over `GB_*`. The only other `x == x` lines are four user `assert`s over `v_int`.
- **`ensures` only** [R]. The condition starts `site.in_ensures`; `Wf` mode returns before the rows; `Call` and `Ret` return `true` in `atom()` (`lower.cpp:13054`); an invariant's atom has `in_ensures` false (`vir.h:1755`) and a loop keeps its own frame row `R.v_fn == old[lh](R.v_fn)`.
- **Well-formedness** [R]. The `acc` of the same cells under the same guard stands before the row, and `requires (none < amt_j) && (amt_j < write)` is in the method.
- **Forms that would break the pairing are refused** [R]: an `ensures` range with no `requires` range (`o5`), another count or offset (`u1` to `u3`), a root that is no pointer parameter (`s2`), a marked parameter (Audit K's `r06`, `r07`, C23). So I found no `old`-marked form the encoder accepts; if you meant another one, it is not determined.
- **Trusted methods** [R]: a declared-only function (`o3`, `o4w`) and a contract type's trusted method and dispatcher (`t3`, `t4`) carry the row after their `acc`; wrong twins fail.
- Not tested: that Silicon rejects an ill-formed read in a bodiless method's `ensures` [I].

## Point 2: the join

- **Nothing lost** [R]. `git diff a40a667e k1 -- src` against `$S/q749-full.diff` (which is p1 to q1 plus the read row, by blob ids): the same added and removed lines per file, and the same context lines. The one difference is a removed two-line `arr_done(...)` call in `selftest_cases83.inc` that Commit 6 had reformatted to one line.
- **S2's branch and `K *const`** [R by probes, both modes unless marked]. `init_cell_value` (`$S/k1-wt/src/backend/encode.cpp:39247`) compares VIR types, which carry no qualifier, so the refusals must come from elsewhere; they do:
  - a member or an element of type `unop const *` is refused by type (`q6`, `q7`, `q10`);
  - a `const` table for a `unop *` cell, local or static, struct, array or scalar, is front-end error #144 (`q1` to `q4`, `q8`, `q9`, `q11` to `q13`);
  - with `#pragma diag_suppress 144` or `diag_warning 144` (C23) the pragma itself is refused, and the local cells are also refused by 6b's "takes the `const` from the cells", the static one by record 0075 item 11;
  - an explicit cast in a cell, `(unop *)table`, through `void *`, `const_cast` (C++), nested, static: all refused (`j1` to `j13`, `j8`, `j8b`).
- Not determined by reading: whether the front end can hand that branch an address constant with no expression for an automatic aggregate. Every local probe went through the expression path. An `--il_display` of `struct S s = { table };` would settle it.

## Point 3: Audit K's S1 on frozen k1

- `n8`, `i12`, `n4`, `n2`, `n7`: verified, C23 and C++20 [R].
- Wrong twins, each failing at its marked line in both modes [R]: `n8w` check, `i12w` precondition, `n4w` precondition, `n2w` check, `n7w` null-dereference (table `{NULL, dec}`), `n7v` check.
- The commit's own pair: `fnptr_kconst_two_lends.c` verified; `fnptr_kconst_two_lends_wrong.c` check at line 65; both modes [R].
- Mine [R]:
  - four lends nested in one expression (`o1`) verified; its twin fails check;
  - a store beside a lend in one expression (`o2a` to `o2e`, also a callee that owns the range) is refused as `unsequenced`, right and wrong forms alike;
  - a store as a statement between two double lends: `o2g` verified, `o2f` fails check;
  - `CHECK(0 == 1)` after two lends fails (`o6w`), so the state is feasible.

## Point 4: the lint's step

Read `$S/lint-owner-c/step2.diff`; ran `scripts/lint_viper.py` as it stood (sha256 1c3b5e127b9e…, the diff's "after" by modification time).
- **Same term, `ensures` only, beside its atom: yes** [R]. The row must equal, byte for byte, the flag row with its consequent replaced by `(cell.v_t == cell.v_t)`; `cell` is a strict `loc`/`member` chain over `block_of` of a `Ref` formal; the lines are `ensures` clauses of one `f_*`, `fnptr_call_*` or `fnptr_ext_*` method; the two `acc` rows stand before it and the value's `acc` is also in a `requires`.
- **Hand mutants refused at their row** [R]: two cells of one K (`k + 1`, a fixed index, another slot, another member), two K, the other K on both sides, `== 0`, `== 1`, `!=`, `<=`, `old` on one side, a second conjunct, no parentheses, the flags compared, in a `requires`, in a `__wf` `requires`, as an invariant, as an `assert`, each atom row gone, the atom made `owns`, wider or no bounds, the row twice, another atom's cells, in a holder over `GB_*`, in `program_start`, over an `int` cell, a guard added, dropped or changed on the row alone, a `<==>` guard; in a declared-only method and in `fnptr_ext_2`/`fnptr_call_2` too.
- Unchanged bases `n8`, `l2k`, `t4`: clean.
- Accepted: `d03` and `d06` (an `||` or `&&` guard on all four rows: still an implication, harmless) and `d04` (F2).
- Not run: `test_lint_viper.py`, `test_lint_mutate.py`, the `fn-read-row` mutant class. `$S/lint-owner-c-report-2.md` was absent at 16:22Z.

## Notes

- **An older false refusal of the lint**: the Viper of `t3` (a contract type with a guarded range of structures) gets 10 problems, none about the read row (the dispatcher's guarded rows; "the guard of a structure's member block lengths"). Frozen c6's Viper of the same program gets the same 10, and both binaries verify the program. No test has the shape.
- One of my mutants (`c04`) was malformed by my own script and is not evidence; its redo (`c04b`) is refused at the row.

## Not reached

`selftest_cases84.inc`, the `check.cpp` hunk (Audit K read it), `internal/encoding.md` and `doc/`; the matrix form under Silicon; C++20 for `t4` and `g2` to `g4`.

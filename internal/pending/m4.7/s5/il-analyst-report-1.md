# il-analyst report 1 (M4.7 s5): Merge M in src/

## Outcome
Both conflicts are resolved and no markers are left under src/. All targets build with no warning or error [R: build1.log, build2.log under
$S/il-analyst]. The self-test gives 5067 lowering cases, 1525 rejection cases, 0 problems [R: st-merged.log]; it runs no Silicon.
**The pre-merge build verifies a wrong program in M4.7's form (finding 7c), and the merged build rejects it** (h_wrong below).

Files (not git-added; lower.cpp and selftest.cpp still show UU): src/vir/lower.cpp, src/viper/selftest.cpp (77-79 then 80-82; s16c before the
fnptr calls), src/vir/vir.h and src/vir/check.cpp (two comments only, S16 note 5). No build/m4.7/s5 path is needed by the commit.

## The join in cov_of (lower.cpp:12631)
Signature: `cov_of(fa, k, env, E* by_leaf, vector<CovTerm>* terms, bool* two_statics)`, each output optional.
- by_leaf: S16's leaf terms only; condition of the routing. No cell term can enter it (only atoms with leaf_eqs).
- two_statics: this row's second reason (two static locals or more cover).
- terms: S16's, collected after may_cover, in the same loop. leaf_eqs.emplace_back sits in the Cover::Leaf branch.
- `if (!same) continue;` is kept in the Leaf branch (defensive; implicit_cover already guarantees a leaf).
**The trap:** git had merged the atom() reader to S16's `if (by_leaf && facts)` without a conflict, which drops the two-statics reason. It now
reads `(by_leaf || two_statics) && facts`.

| reader | line | needs | why |
|---|---|---|---|
| atom(): distinctness of two output atoms | 13221 | cov | the row stands under !cov |
| atom(): an output atom's permissions and facts | 13378 | cov, by_leaf OR two_statics | a disjunctive cover cannot frame facts |
| read of `*r` in an ensures | 15957 | by_leaf only, then leaf_cover_read | the routed value is `*r` only under a leaf term (792) |
| block_returns: given/covered rows | 23668 | cov | rows stand under !cov |
| closure_cover | 25127 | cov, terms | which term carries the block |
| closure_cover's readers: conjunct 9572, leak row 24635, return rows 25189 | | ClosureCarry | S16's text, no M4.7 change there [R: diff of HEAD vs base] |
leaf_cover_read has one caller (the read) and keeps may_cover.

## Functions both sides changed [R: $S/il-analyst/funcs.py over the two diffs against ff30f999]
- cov_of: the conflict above. Right.
- atom(): M4.7 skips pairwise rows of static-rooted sites and uses no_range; S16 changes the cov_of read. Right after the fix above.
- call_atoms: M4.7 adds static_passed texts and less_kept_statics; S16 adds older_text in own_param. They compose: older_text only chooses
  own_perm or perm for `m`, and less_kept_statics then subtracts from either. Right (read, not attacked).
- stmt(), If case: S16's `Equated` guard around then_body, M4.7's function_type_rows after. Independent. Right.
- function (method lowering): S16 adds runs_last; M4.7's dispatcher comment, type clauses and leak rows are elsewhere. Right.
- Point 7: M4.7 adds no Expr or Stmt kind; a call through a pointer is Expr::Call of the dispatcher, so S16's calls_in counts it [R: vir.h
  diff]. A dispatcher body with a goto clears runs_last, which is the old-text-off side [I].
- ens_amount is listed by the script only because may_cover was added after it.

## Self-test files against base0 (58d8bcb6) [R]
10134 files against 10030: 104 new (all s16*). 57 differ: 54 only by S16's loop-apart guard `(O != null) ==>` (checked by
$S/il-analyst/classify.py, which removes that guard and compares); 3 are owning_cover_closure_dropped, _once, owning_cover_pick_leak (S16's
listed return rows).

## Programs (all in $S/il-analyst/probes; C23 unless said; Silicon through memrun, one at a time)
| program | what | merged | base0 |
|---|---|---|---|
| a_ok / a_wrong | two-leaf static struct + owning-param cell, `*r == 5`, declared-only fn | verified / check L20 | a_wrong: check L20 and L22 |
| b_ok / b_wrong | two handed-out `static int`, declared-only fn | verified / check L28 (41 s, 44 s) | not run |
| f_ok / f_wrong | two-leaf struct + `static int` cell, `*r == 5`, declared-only fn | verified / check L25 | f_wrong: check L25 and L27 |
| g_ok / g_wrong | the same through a contract type | verified / check L26 | not run |
| **h_ok / h_wrong** | the same, the check inside the function that owns the struct (`s.b == 5` under `q == g`) | **verified / check L20** (c23 and c++20) | **h_ok: check L20; h_wrong: VERIFIED** |
| c_two_cells_fact | two static cells, user fact `*r == 5` | exit 3, internal check (contract well-formedness) | the same, exit 3 |
| d_block | block clause beside the handed-out struct | exit 2, unsupported_declaration (rule (B)), L6 | not run |
| d2, d3 | block clause beside a handed-out `static int *g`, declared-only fn and contract type | the same refusal | not run |
| e_ok/e_wrong | contract type with an owning parameter | exit 2: `owning` on a function type is refused (M8) | not run |
The lint is clean on the .vpr of a_ok, a_wrong, b_ok, f_ok, f_wrong, g_ok, g_wrong (7 files, $S/il-analyst/vpr).

**h_ok.c / h_wrong.c are the must-fail test of S16's point 3** (finding 7c), ready for whoever writes tests: h_ok verified; h_wrong
`error check @ L20`. The block-clause half of point 3 is a refusal (d_block), not a verdict.

## Doubts, for you to decide (none blocks)
1. **Finding 7b asks for two things I did not build.** (i) A self-test whose text shows `!C ==>` for a handed-out static with an owning
   member on a bodiless method: no such program passes, because rule (A) refuses it (encoder and check_program's bodiless_statics) [R code].
   (ii) An internal error, not "uncarried", where such a static's closure site is not found: unreachable for the same reason; on a body the
   return rows fail closed [I]. I would add nothing; if you want the backstop it is about 8 lines in closure_cover.
2. **Rule (B) now refuses more than the mechanism needs.** In d2/d3 the static carries no block, so S16's rule would hand it to the caller.
   Fail closed; narrowing is a record change. The refusal's text (encode.cpp:19590, "that block would be lost without a leak report") is no
   longer true for such a cover: edg-backend's file. Record 0076 item 8 (B)'s reason needs S16 note 5's edit.
3. c_two_cells_fact ends as an internal check on both builds (S16's record names this fail-closed case; M8). Not a merge change.

## Not run
No run_tests.py (so S16's tests, point 2, and the suite's Viper against V-A and va/vb-list, point 6, are not checked); no Silicon on the
self-test cases; the full lint of the self-test directory; format of anything beyond a clang-format dry run of my four files (clean).

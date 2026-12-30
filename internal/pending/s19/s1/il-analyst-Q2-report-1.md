il-analyst-Q2, S19 session 1, Part B. Paths are under S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1.

OUTCOME: lower.cpp draft and selftest_cases120.inc are done in S/q-wt and behave as record 0086 items 6 to 9 say on every program tried.
TWO STOPS need a decision, and the lint must change before a full check can pass.

STOP 1 (self-test, a fifth one beyond answer 2222). `fql_rej_in_do_once` (src/viper/selftest_cases32.inc, in_loop(..., LoopForm::DoOnce, false))
  pins the do-once position that 2222's rule opens. `cerastes-vir-selftest S/q2/st-new` (log S/q2/st-new.log): 6244 lowering, 2012 rejection,
  1 problem: "expected a diagnostic containing \"a quantifier outside the `requires` and `ensures`\", got 0". Not removed. I would remove it
  as the other four (fqp_once_* hold the position).
STOP 2 (an `expect:` line of an existing test, not among the six flips; owner's, invariant 1). tests/run_contracts/forall_decides.cpp L11:
  `ensures(cerastes_forall(<lambda>) || 10 / n == 1)`. Base: unsupported_annotation "a quantifier on the left of `||`". After: that position is
  accepted (item 8(b)), so the argument rule speaks: "error #cerastes-forall_function" at L11. L18 (a ?: condition) unchanged.
  I would ask for L11 -> `rejected cerastes-forall_function @ L11` as a seventh flip; its comment "refuses a quantifier in these positions" also goes stale.

MEASURED (points of the briefing)
1. A ?: arm needs no edit in loop(): one invariant line `c ? (forall) : true`, right verifies, wrong twin 1 error at the invariant, use after
   the loop right/wrong (S/q2/arm/sil.log, sil-use.log).
2. No wrong do-once annotation verifies on the base (dead or freed pointer under a `pure` application: exit 3 where a `check` says lifetime).
   Pre-existing and not do-once: `same(p)` (no reads, returns p != NULL) with a dangling p verifies in a `check` and in do-once, though direct
   `p != NULL` errors lifetime (S/q2/once/). Possible M8 note. After: once_app.c -> "once_app.c:8: error: lifetime: in `first(p)`: uses `p` after the
   object it points to may have ended"; once_app_right.c verifies (S/q2/after/: the must-fail test and twin for test-mutator).
5. pure_or: every non-top-level quantifier in a `pure` requires fails on base (internal_inconsistency; left-of-|| unsupported_annotation), so
   E4's refusal is needed (E1 would otherwise let left-of-|| in). `pure` ensures forms verify (S/q2/pure/).
6. E22: every pointer argument that reaches lowering exits 3, in `check` and in the do-once invariant (pointer local too); no verified program
   would be refused (S/q2/e22/, lane il-analyst-Q2-e22b).

EXISTING PROGRAMS THAT CHANGE VIPER (item 9 and all of Part B): NONE.
  `regen_vpr.py --out S/q2/regen-all --cerastes S/q2-test/build/cerastes -j 8`: 19893 files written, missing 0; against S/base/vpr with paths
  normalised, 39786 .vpr/.map compared, differ 0, new 0. Self-test Viper: 0 of 6216 differ. Nothing for the owner before Commit 2.
  Outcomes of rejection tests with a quantifier (S/q2/rej.py, without Silicon: 181 files, 336 runs): the six flips of section 3 (both modes) reach
  the solver, and forall_decides.cpp (STOP 2). Rejection tests WITHOUT a quantifier were not run with E3 (not built).

THE ADVISOR'S FOUR POINTS
(1) `forall(nonneg,b,5) || (c>0 || c<=0)` over int b[4]: check -> out-of-bounds; invariant -> out-of-bounds and permission (S/q2/nest/left_unframed_*).
(3) The encoder draft now also refuses `forall || atom` and `forall || instance` (new holds_resource_call, in E1 and the patch); left_atom.c exit 2.
    Instance case not probed by itself.
(4) `g||(g2||Q)`, `g?(g2?Q:1):1`, `g||(g2?Q:1)`, `(Q||g)||g2` as loop invariants: each verifies, each twin fails (invariant-preserved, 1 line);
    two of them as `check` likewise (S/q2/nest/). Accept as chains. But `g || (forall && b[0] >= 0)` puts the quantifier into the guard of the
    right operand's rows: it verifies, the lint refuses it, and item 8 says "no quantifier stands in a guard" (said of left-of-||). Open: lint
    accepts it, or lowering leaves the quantifier out of those rows' guard (asks more). I did neither; no wrong twin of it was run.
(2) Text already matches the draft.

DELIVERED
- S/q-wt (git diff; 360+/77-; format.sh --check conforms): src/vir/lower.cpp (binary: left-of-|| guard; both quantifier rewrites by has_forall;
  Stmt::Check splits; do_once draws rows via new once_obligations and splits a quantified invariant; fq_check_rows reach; fq_base_formals
  through nested applications), src/viper/selftest_cases120.inc (new, git add -N), selftest.cpp (include and call), selftest_cases32.inc and
  113.inc (the four 2222 removals, one comment). loop() and call_atoms not edited.
- Wording: a quantifier clause of a do-once invariant is not added to the later clauses' prior (no quantifier in a guard; asserted first).
- S/q-encode-check-edits.md (E1 to E5, C1 to C4) for edg-backend; S/q-encode-check-tested.patch (E1, E2, C1 to C3; applies to q-wt).
  E3 (E22), E4 (pure requires), E5 (retags), C4 are NOT built or tested.

CHECKS RUN
- cases120 in Silicon: 28 of 28 (14 right 0 errors, 14 wrong exactly 1 error at the expected line); lane il-analyst-Q2-fqp/table.tsv.
- 45 position programs: all as expected (lane il-analyst-Q2-pos); the three do-once ones re-run after the last lower.cpp edit: same outcomes.

LINT (lint-owner's; check.sh lints self-test Viper). `lint_viper.py S/q2/st-new/fqp_*.vpr`: 30 problems in 28 files. Kinds:
 a) loop invariant under ||/arm: "a user quantifier is a clause of its own (... under at most a guard)" / "one parenthesis (G) ==> (forall" for arms;
 b) check/do-once arm rows: "the guard is one parenthesis ..." (`v_g ==> (forall` unparenthesised bare bool); c) "the guard of an `assert` reads
    the heap" (check/invariant where g reads memory); d) pure ensures `Q || r >= 0`: "has no framing row assert PRIOR && GUARD ==>" (the row is
    unguarded by design, stricter); e) the and-under-or shape of (4). Logs S/q2/lint-fqp.log, lint-pos.log, lint-nest.log.

SOUNDNESS, one emitted line per position (lane-runs/il-analyst-Q2-pos/*.vpr unless said; triggers are `{ loc(block_of(..), q0) }`, a contract's)
- right of || in check: q2/st-new/fqp_check_right_of_or.vpr:66 `assert (!v_g__0) ==> (forall q0: Int :: {..}`
- ?: arm: q2/st-new/fqp_check_arm.vpr:66 `assert v_g__0 ==> (forall q0: ..`, rows 69, 70 guarded the same
- loop invariant arm: inv_arm_other.vpr:177 `invariant (((v_c__2 > 0) ? 1 : 0) != 0) ? true : (forall ..`
- left of ||: chk_left.vpr:122-125 the quantifier's rows `assert forall` (no !g), 126 the claim `(!(c > 0)) ==> (forall`
- do-once: once_arm.vpr:124 `(c > 0) ==> (forall`, 127, 128 the same
- guard reads memory: chk_right_heap.vpr:125 `(!(s->x > 0)) ==> (forall`, 126, 127 permission rows without that guard, 128 value row guarded
- negative position: self-tests fqp_rej_negated_in_arm, fqp_rej_in_cond_condition; probes chk_in_cond, chk_under_not exit 2; negq_rej_* and
  fq_rej_left_of_or green.

NOT RUN: check.sh, run_tests.py as a whole, run_selftests.py, lint of the six flipped tests, the flips' must-fail twins, E3/E4/C4.
CLEANUP OWED: worktree S/q2-test (throwaway, temp patches) and S/frozen/q2test, lane binary q2a. No process of mine is running. No counsel calls.

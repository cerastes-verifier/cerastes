# Audit LL (Opus, 30 minutes): the lint of Part L

You are the soundness-auditor, a fresh instance. Read `$S/briefings/common.md` (you spawn no agent); record 0078 (`$W/internal/decisions/0078-const-objects.md`) items 1, 2 and 13; record 0067 items 1, 3 and 17; `$S/part-l-rows.md` (the emitted text); `$S/lint-owner-report-1.md` (its "What the rules accept"), `$S/lint-owner-b-report-1.md`, `$S/counsel-report-1.md` (change 3: only the lint sees a freeze of too few elements).
**What is read:** the diff of `scripts/lint_viper.py`, `scripts/lint_mutate.py` and their tests to the snapshot's parent. The oracle for programs without a freeze is the BASE lint (the parent's file).
**You write** your report and probes only, under `$S/audit-ll/`. No verifier run; lints with `CERASTES_JOBS=1`.
**The question: which wrong Viper of a program with a `const` local passes the lint?** Edit emitted files (`$S/part-l-rows.md` names them) by hand, one or two rows at a time:
1. the freeze missing, doubled, moved in front of the last initializer store, moved into a branch or a loop, for another local, of one leaf or one field only, at another amount, of the liveness; the `internal` rows in front of it weakened;
   **The array's freeze `fz_arr_T`** first of all: the method without its body or with a trusted tag (it would be assumed); any clause weakened, strengthened or dropped; a second method of the name; a call with another count, another array's first slot, another cell type; a call that is no freeze; the method present without a call; the old quantified `exhale` in its place;
2. exits: at the wrong amount before and after, in a landing, after a `break`, in the second of two blocks with a local of one name; the `exhale` and its rows disagreeing; one leaf's row missing;
3. loop rows over a frozen array: a wrong amount in one of the entry, invariant and edge rows;
4. an `exhale` with an amount that no rule reads any more because `lint_freezes` took it; a rule of today that now accepts more (compare with the base lint over altered old files);
5. what `lint_freezes` says it cannot see: is the admission complete and exact?
**Report:** `$S/audit-ll/report.md`: the verdict in the first line; blocking, should-fix, notes; what held; not reached. Hand back at most 30 lines.

# AUDIT H1rL (M4.5e2 session 5): scoped re-read of the lint fix batch (saved by the orchestrator from the hand-back)

*(Note at the close: the probe directories this report names under `build/m4.5e2/s5/` (`audit-H1/`, `audit-H1r/`) and the snapshots `refs/tmp/e2-s5-*` were deleted at the session's cleanup; the probes that became tests are under `tests/memory/`.)*

Scope: `git diff 6c2790b9 refs/tmp/e2-s5-B2L -- scripts/lint_viper.py` (+65/-4) with its twins; about 15 minutes.
**Verdict: no blocking finding.** No change loosens a G rule or lets Silicon assume more than before: change 1 (G2's
exact tail) only adds refusals (lint_viper.py:4697-4707, :4749-4752); changes 2 and 3 only add conjuncts after the token
ghost (each newly admitted guard `GT && tk && C...` implies the already admitted `GT && tk`); the new conjunct is pure
(`LOOP_DISJOINT_NULLSAFE_RE` :10514, anchored); the lowering's shape matches (lower.cpp:24455-24461;
n5_struct_part_maybe_null.vpr:143). Six notes:
1. The reversed pair order is admitted in both new forms (logically equal, as the older plain form; harmless).
2. (Worth a small fix, exactness) `LOOP_PART_BOUND_RE` (:10586) admits `loc(member(member(R, 0), 1), 0)` (never emitted)
   and refuses `loc(member(loc(member(R, 0), 0), 1), 0)` (the nested-member form emitted elsewhere): fail closed on a
   nested structure's array part beside a heap range place; not determined whether the lowering emits it there.
3. The tie of T to R is syntactic (`v_s__1 := null` between snapshot and loop clean; `var t__5: Ref := v_q__2` not read
   as an assignment, shared with the older `loop_place_ghosts`); neither widens what is assumed.
4. (Test) the condition `line < loop.head` (:10642) is pinned only incidentally (test_lint_viper.py:21573-21578 names it
   but has no such case); a regenerated fixture could drop the pin. Ready twins: a snapshot inside the body (P8, P9).
5. `ARRAY_VIEW_TYPE_NAMES` (:4601-4608): only int, long, long long occur in emitted tags; others unverified (comment
   text, fails closed).
6. The one-cell free view's own one-object text is still not pinned (unchanged).
Probes P0-P11, T0-T4 (scratchpad, outside the repository).

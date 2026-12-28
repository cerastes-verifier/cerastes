# il-analyst-l4 report 1 (M4.5e3 s4): the finishing pass over Commit 6's sources (Part F2) after Audit M

X = S/f2-wt, D = S/il-analyst-l4.  Counsel calls: 0.  **SRC F2 FINAL**: self-test 6,050 lowering, 1,948 rejection cases, 0 problems.

## Changes (all in X/src; nothing in W)
1. Finding 1 (`lower.cpp`): `FqClass::held/unheld` (set by `contract_read`), `note_member_ground` (in `forall_expr`, clause modes only), `emit_member_ground` from `emit_assert`, map `member_ground_`.
   Line: `assert perm(loc(member(X, k), c).v_<cell>) >= none` directly before the row, only where NO read of that class found a site and the base is a member first slot.  `c` = the class's index constant
   (0 for `a[i]`, the auditor's line; 1 for `a[i + 1]`, which slot 0 would not settle).  An `assert` of a truth; category `internal`; not counted by drop_assert.
2. Finding 5 (`lower.cpp`): `member_argument_name` (place_text of the node) in the loop/check rows, the application rows of a loop and a check, and `range_call_text` (spelled, member only).
3. Finding 7 (`selftest_cases113.inc`): `fqa_rej_do_once_invariant`, `fqa_rej_keeps`.  **Neither reaches the member rule**: a `do ... while (0)` invariant refuses every quantifier first ("not in a measure, a
   `do ... while (0)` invariant"), and a `CERASTES_KEEPS` refuses first a part that reads memory with no getter ("a part that applies no getter and reads memory").  The cases pin those texts.
4. `fqg_rej_application_quantified_deref` expects W's text "a quantified clause of the callee reads it" (a substring of X's message); encode.cpp comment near 34590 corrected (`a->m` of a whole array is
   refused above; `a[r]` stands).  W has the same false comment at 34305 (committed in Commit 5); X's version replaces it.
   Also new: `fqa_unheld_ensures_fail`, `fqa_unheld_call_fail` (body `a[i] >= 1`: the old `nonneg` holds of the default and gives no `postcondition`).

## For the orchestrator
- **OLDER, not F2: the same exit 3 exists for a FORMAL pointer on the base binary** (S/frozen/base).  Failing `ensures` without its atom, body read `a[i + 1]` (D/basep/formal_next.c: exit 3) or with a
  guard from 1 (D/basep/g2.c: exit 3).  Audit M's "formals are clean" holds only for a body false at i = 0.  Global arrays: same mechanism, not probed.  Fails closed.
- **RESIDUAL for member arrays**: where the clause's body is false only at some i != 0 (D/p/h8.c, `!(1 <= i && i < n) || a[i] > 0` over `p->a`), the line's instance is vacuous and the run still ends exit 3
  beside the two right errors.  As for a formal today.  No ground term fixes it in general (the failing i is unknown); a fix would be in how Silicon's own check is reported.  Suggest: record as a limit.
- "no program that verifies may change its text": a new program whose range is empty (`n == 0`) with no atom in the clause verifies and now carries the line.  No baseline or draft program is such.
- "forms `&q->val`, but `q` may be null" is left: it is the member-address row that code decays print too, not a text about the quantifier argument.
- The positive/negative F2 rejection files' message texts differ from m1 (same tags and lines, 17 and 7): that is the encode.cpp text already in X when I took it over, not mine.

## Evidence (under D unless named)
- Probes before the fix (run1.before.log): `ensures` param (e1), global structure (e2), call (c1) exit 3; loops (l1, l2), check (k1), scalar-array callee (c3), function-pointer conversion (f1), a range atom
  beside (e3) clean.  Function-pointer types with a member quantifier are refused.  Loops are clean because Silicon's invariant check carries the user's category.
- After (run3.log): e1, e2, c1, h1 (`a[i + 1]`), h3 (two classes), h4 (`bool`), h5 (symbolic count), h6 (`pure` application), h2: exit 1, no internal row.
- Drafts: `drafts/forall_member_unheld_wrong.c` (11 rows: param, global, `a[i + 1]`, application (two permission rows), call; c23 and c++20 match exactly, 0 internal) and its twin
  `drafts/forall_member_unheld.c` (verified in both modes, 7 functions; `gcc`/`g++` 15 `-Wall -Wextra -Werror` syntax check clean; not run through run_tests.py).
- Self-test files: S/base/st 11,938 identical; S/f3-v0/st (Commit 5) 12,010 identical; S/m1-v0/st 12,096: 10 differ, `.vpr.map` only and only in the member's name; new: the two fqa_unheld_* pairs.
- Silicon (run_tests.py -j 2): the two new cases PASS; the 10 map-changed cases PASS.  c1.c of audit M shows `s.val`, `s.val[0..5)`; D/p/t1.c shows ``reads `gs.a[0..4)` ``.
- X/tests F2 files (20), m1 against X, both modes, no prover (`cmp.sh`): every `.vpr` identical; `.vpr.map` only member spelling; not re-run through Silicon (text unchanged).
- Not run: the lint (lint-owner3's), run_tests.py on X/tests, regeneration of the corpus, check.sh.  auditor-m's g1.c as a whole did not answer in 280 s (load about 110).

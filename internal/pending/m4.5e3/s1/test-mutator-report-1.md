# test-mutator, session 1, Step 0: report 1

No UNSOUND finding: no wrong-contract twin verified. Nothing was written into W/tests or anywhere outside S.

## 1. T-F (table: `S/t-f.md`)
- **One row outside §2 (question for the owner before Commit 7's code, session 5):** `const_stat_struct_reject_quantifier.c`
  L22, `cerastes_forall(above, P.x)` with `P` a `static const` structure. Record item 8 as written accepts that argument
  (probe: `requires(P.x == 3)` verifies on the base in both modes), so the pin would flip and is not in F-1 to F-4.
  Recommended: A1 refuses a read of a read-only block as a quantifier's argument (fail-closed; the pin stays).
- F-1 to F-4: all confirmed from the raw texts. §2's text-only list: every entry seen but
  `array_rows_param_depth3_reject_pure.c`, whose message no part re-words (no change expected).
- Watch list (other A2 invariant text in five old_loop files; three "Part E" texts that 416's list does not name): in the table.
- Raw texts: my own capture on the frozen base (6720 runs, all exit 2), as S/base/rej-out was not ready.

## 2. T-S for F1a (table: `S/t-s-f1a.md`)
29 hand-built fixtures (`test-mutator/ts/gen_ts.py`, spellings from the baseline's Viper): each gave its expected outcome
on the first run, each twin at its intended row, 2.9 to 9.8 s; every planted `assert false` (13 fixtures) reported.
Outcome row 1 of T-S ("built as written") for: 1x1 and 2x2 slot classes, 8 trigger sets (method and `f__wf`), nested
steps, bool and pointer leaves, facts (c) and (d) per leaf, a marked root with a member step.
Two further fixtures (`*_wrong_cross_evidence`) hold a deliberately wrong (c) or (d) across leaves and verify: evidence that
the twins beside them are sensitive, not wrong contracts accepted by the planned rules.
Limit, unchanged from 0061 item 6: a three-class clause instantiates only when each binder has a term.
Not run: the lint on these fixtures.

## 3. F1a's tests, pre-registered (`test-mutator/f1a/`, 18 files = the cap)
8 positives `forall_struct_{two_leaves,leaf_apart,leaf_kinds,neighbours,nested,old,unindexed,types}.c`; in `negative/`:
| twin | expected after F1a |
|---|---|
| two_leaves_value | postcondition |
| two_leaves_caller | precondition |
| leaf_apart_shared (holds only if two leaves were one ghost) | division-by-zero |
| leaf_kinds_value | postcondition |
| neighbours_past (off by one) | permission |
| nested_member (wrong member) | postcondition |
| old_other_leaf | postcondition |
| unindexed_wrong | postcondition |
| types_unframed (range of another type) | permission |
| reject_forms (`p[i].a[0]`; 9 trigger sets) | rejected unsupported_annotation, 2 rows |
- Frozen base: all 18 rejected `cerastes-forall_function` at the quantifier lines, both modes (`test-mutator/run-base/`).
  The 8 positives compile with `-Wall -Wextra -Werror` (gcc and clang, c23 and c++20); the negatives too.
- The "expected after" column is a prediction that nothing can check yet. The `p[i].a[0]` tag is the least certain
  (today's text for a second index under a binder is `unsupported_annotation`; the forall_function gate hides it).
- Session 2: a pin of a member in a loop or `check` is deliberately absent (F1b lifts it in session 3).

## Ran / did not run
Ran: 36 frozen-base `cerastes verify` of the drafts; 29 + 13 Silicon runs (at most 3 at once, each through memrun);
6720 rejection runs (3 jobs, inside one memrun, no Silicon); 2 probe verifications. Did not run: run_tests.py, the
lint, the self-test, scripts' self-tests. Counsel calls: none. No process of mine is left (one waiter of mine stopped).

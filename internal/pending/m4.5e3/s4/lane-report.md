# mutator-lane report 1 (M4.5e3 session 4)

M = S/mutator-lane (driver.py, mut/<queue>.jsonl one line per run, log/, cand/). No counsel call. No encoder fault seen: no wrong program verified with any
emitted Viper as it is. All my processes are stopped.

## Gaps (say first)
1. **Commit 5, closed now.** Dropping the f__wf POST-state framing row of a structure-global leaf (bodyless declaration, ensures reads past the array)
   made the whole program VERIFY; the lint of the tree then accepted it. Now: test landed (below), and X's lint (lint-owner3) refuses the mutant
   ("no framing row for hvq_..._post"; re-run here on M/cand/gleaf_{only,decl,post}_mut.vpr).
2. **Commit 6, member arrays, post state, `gt.val` and `p->val`** (M/cand/mpost_global.c, mpost_formal.c: bodyless, ensures a quantifier over 5 of 4):
   base 1 permission error, row dropped: VERIFIES. X's lint refuses both drops. No must-fail of the 11 files fails on a GLOBAL member array's post-state
   framing row (no such row there at all); formal ones only pass or are trivial. A twin is wanted if the lint is not to be the only net; not landed.
3. **Lint-clean and no must-fail in the files run (older mechanisms, same code path as killed rows):** in f__wf over a member array, pre state:
   a binder-free read's framing row (`the contract of _ reads _ without owning it`), an application's framing and precondition rows (`calls _, which
   reads _ ...`, `whose _ may not hold`), division and subtraction overflow rows; over a formal or a global without member path the same kinds
   (log/wfgap6.log, wfgap.py's output; "killed" there is judged by kind within the queue only, so a kill elsewhere in the tree is not excluded).

## Tests landed in X = S/f2-wt (git add -N)
- tests/memory/negative/forall_global_contract_struct_post_wrong.c: permission @ L24.
- tests/memory/negative/forall_global_contract_behind_application.c: permission @ L30, L37, L44, L51 (Audit ML's shape, both orders, `g` and `t->val`).
Each through the harness on frozen/m1, both modes, 2 passed; --check-headers in X: 15729 of 15729 (run after the second file).

## Counts
Mutants judged: `killed` = an expected report lost or the mutant verifies; `passing` = a drop or weakening on an `assert` that passes in the base, not run
(it can only take an assumption from what follows: no expected error can go); `trivial` = a method with no error.
| queue | what | mutants | killed | passing | trivial | survive | new error only |
|---|---|---|---|---|---|---|---|
| p1 (session 4) | Commits 3, 4: rows not run by session 3 | 171 | 11 | 63 | 0 | 84 | 13 |
| c5 | Commit 5, 7 files, drops + every f__wf row + facts (and 5 must-verify twins' facts) | 399 | 36 | 77 | 32 | 246 | 8 |
| c5b | forall_global_contract_forms_wrong (+ forms.c facts) | 105 | 8 | 66 | 8 | 23 | 0 |
| c5w | Commit 5 weakenings, sample by kind (>= 8 each) | 371 | 38 | 192 | 0 | 124 | 17 |
| c6 | Commit 6, 11 files (frozen m1), drops + f__wf rows + facts | 613 | 43 | 433 | 57 | 77 | 3 |
| c6w | Commit 6 weakenings, 37 kinds, up to 10 each | 302 | 18 | 147 | 0 | 124 | 13 |
No invalid run, no bad base. (A first c5b run with absolute paths in the map was thrown away and run again: M/out/c5b_badpaths.jsonl.old.)

## Read survivors
- Ghost facts of f__wf (range, tie, keep): dropping them only adds errors or changes nothing; several are needed by no file (fail-closed side).
  Commit 6's must-verify twins' facts were NOT run.
- Weakenings that survive on a failing row (c5w, c6w): each I read raises a bound inside the negated antecedent of the pure function's
  `!(range) || P`, a quantifier's `int` range guard, or a loop invariant's own bound: stronger or unrelated, no off-by-one that a twin misses.
  The `weaker` label of sample.py is textual (the last top-level `==>`) and wrong for these.
- p1 survivors (passing framing rows of entry and end runs, single facts of an invariant): session 3's picture, nothing new read.

## Not run (owed)
- Commits 3 and 4 drop rows: 113 left (old_loop_wrong 30, check_alias 12, check_second_read 8, old_loop_pairs 8, reads_apart 8, binder_free_unwritten 7,
  leaves 7, binder_free 6, main_global 6, outside 6, const_local 5, global_unheld 5, member_false_alarm 5). Go on:
  `driver.py p1 <seconds> $(tr ' ' '\n' < M/specs_p1.txt | grep -v ':ex$')` with `. S/frozen/base/env.sh`, through TMPDIR=M/tmp.
  `exhale` drops (scope end, older shape) skipped on purpose.
- Session 2's rest (eight struct files) and the weakening sample over the struct files (M/sample.json, 345): not run.

## Method and its limits
viper_mutate's own mutants and verdicts (HEAD's scripts copied to M/scripts), other methods' bodies removed. Viper: S/base/vpr (old files),
frozen f3 (Commit 5), frozen m1 (Commit 6). Lint verdicts of the HEAD copy are worthless for global quantifiers (it cannot read them): W's or X's used;
the c5 wfgap verdicts "CLEAN" of the first pass were W's lint before lint-owner3's rule. Runs: 2 (3 from your word); the harness runs were made with the
driver paused.

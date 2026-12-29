# mutator-lane report 2 (M4.5e3 session 5): the resumed lane, 22:05Z to 22:59Z, complete

M = S/mutator-lane. Same base and method as report 1 (which holds the lint finding and the drafts' table). Results: M/mut/{ten,facts,p1,s2,wk}.jsonl, M/dmut/.
Two verifier runs; no run was killed by memory; all my processes are stopped, the 00:00Z timer too. No tree file changed. No counsel call.
**No hole found, and no wrong program verified with any emitted Viper as it is.** M/out/VERIFIED_* are MUTANTS that verify, that is killed mutants.

| queue | run set | judged | killed (verified+lost) | new error only | passing / trivial (not run) | survive | invalid |
|---|---|---|---|---|---|---|---|
| ten: the 10 new must-fail files of Commit 6 (all mutants) | 285 | 285 | 37 | 1 | 197 | 50 | 0 |
| facts: f__wf facts of Commit 6's must-verify twins | 67 | 67 | 0 | 12 | 0 | 55 | 0 |
| p1: Commits 3, 4, lint-clean drops | 43 | 43 | 3 | 7 | 23 | 9 | 1 |
| s2: session 2's 8 files, lint-clean drops | 249 | 249 | 12 | 0 | 237 | 0 | 0 |
| wk: weakening sample, lint-clean | 209 | 209 | 0 | 9 | 114 | 86 | 0 |

## Survivors, read
- ten, 26 facts + facts, 55: a dropped `requires` fact only removes an assumption (fail-closed). 12 facts of the twins are needed (the positive fails without them).
- ten, 24 check rows, NONE in an f__wf method: 23 `invariant` clauses dropped in app_loop, loop_alias, two_arrays_loop (sibling rows that pass in their file; the
  application-precondition, range, initialized and overflow rows of a loop invariant over `s.val`) and 1 postcondition conjunct (unheld L225, kind killed in 7 files).
  These are older loop rows (record 0062); plain-array twins expect precondition and uninitialized at application invariants (ptr_spec_loop_offset_apply_wrong,
  pure_do_once_invariant_outside_requires). No out-of-bounds instance was found by that grep. No draft.
- p1, 9: 5 invariant-entry and 2 uninitialized and 1 out-of-bounds `invariant` clauses on passing rows; 1 assert at check_alias L173 (permission, the
  v/d sibling pair gives the one report: redundant).
- wk, 86: 31 guard-true (the row gets stronger); 44 bounds raised in an assumed position (stronger); 11 by polarity weaker: 6 widen the one-past premise of a
  member-length typing prior inside a division row (the goal does not depend on it), 5 widen the user's own `0 <= i` in a loop invariant. No off-by-one a twin misses.
- p1 invalid: old_loop_pairs_wrong L264 (`invariant` dropped) ran to the 900 s timeout: a real timeout of the mutant.

## Drafts (now mutator-tests3's)
The six row drops that were left each lose their expected error: unframed_wrong rows 123, 141 (permission @ L22, L27), precondition_wrong rows 432, 455, 479, 523
(precondition @ L25, L30, L36, L40). Judged against the pre-registered expect lines, not against a base run. With the 4 overflow drops: all 10 target drops killed.

## Not run, and why
The lint-REFUSED drops and weakenings of p1 (74), s2 (42), wk (136): the lint holds them; whether a twin also fails on them is not known. No c++20 pass.
"Passing" mutants are not run by construction (a drop on a passing `assert` cannot lose an expected error); rows that no must-fail anywhere fails on are not
sought beyond the kinds read above.

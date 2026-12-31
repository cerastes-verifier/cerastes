# edg-backend-T2, report 1: Commit T

Verdict: done and proved against S/side-join1. S/t2.patch (src/ only, 8 files; applies on m4.8 651d033aa9; made on c9996460f0, no src/ change since).
Needs from you: S/t2-doc.patch (two console quotes in doc/ with the old `old(` spelling; not my file, not applied).

## Files
src/backend/{diagnostics.def, encode.cpp}; src/vir/{check.cpp, lower.cpp, vir.h}; src/viper/selftest_cases{38,46,60}.inc (comments).
selftest_cases120.inc: T's hunk dropped (S19 replaced that case and its label).

## Added to T's table (edg-backend-T-report-1.md; its other rows stand)
| Old | New | Where (patched) | Program |
|---|---|---|---|
| (with `L == old(L)`, which `cerastes::not_invalidating` ...) | `L == cerastes_old(L)` | backend/encode.cpp:10177 | doc/modules/ROOT/examples/annotations/not_invalidating_replaces.c |
| (write `b == old(b)`), two places | `b == cerastes_old(b)` | vir/lower.cpp:15845, 46296 | doc/modules/ROOT/examples/annotations/not_invalidating_bodiless.c (map); self-test fnptr_decl_loaded_beside_static |
| `cerastes_old` outside an `ensures`: "a conversion to or from a pointer type" | "`cerastes_old` outside an `ensures` (in a loop invariant only the entry value of an element, under `cerastes_forall`)" | backend/encode.cpp:41606-41625 | S/t2-probes/pos_chk2.c; tests/memory/negative/old_loop_invariant_reject_{cell,elem,scalar}.c, pred_walk_reject_old.c |
| vir.h:94 "representable, accepted by nothing yet" | comment rewritten to what is accepted | vir/vir.h:94-96 | none |

Notes on the third row: it is a condition that picks the TEXT only (operand is a call of `cerastes_old_`); same category, line, column.
The second error on the same line ("type const void * (a pointer to void)") is unchanged: M8 if you want it gone.
Other refusals that write `old(..)` about a construct ("`old(*p)` of a whole struct (write `old(p->x)`)" and about 20 siblings in encode.cpp) are unchanged: not asked, and `old(..)` is the attribute spelling.

## Measured (frozen S/frozen/t2 = c9996460f0 + S/t2.patch)
- Build: no warning in our sources (30 in EDG's lexical.c and macro.c, EDG's own flags). format.sh --check: 201 files conform.
- cerastes-vir-selftest: 6405 lowering cases, 2078 rejection cases, 0 problems. cerastes --selftest: 6319 checks passed.
- Proof against S/side-join1 (S/t2-tools/cmp.py, output S/t2-cmp.txt), UNEXPLAINED 0:
  regeneration 42,530 files: every .vpr identical, 255 .map differ in the message column only;
  self-test files 12,810: 28 .map differ in the message column only;
  refusal texts 7,713: 208 differ, each line explained by a message rule; record (tags, lines) 7,713 runs, 0 differ, 0 header mismatches.
  Columns: the .map columns other than the message are equal; refusal lines differ only in the message.
- lint_viper.py over the 283 files whose .map changed: clean. No lint key holds a changed text (grep of lint_viper.py, lint_mutate.py).
- Not run: lint_mutate.py, check.sh, any verifier run (the probes and --selftest went through memrun).
- join1 is at 442d031b66; the tests added on m4.8 since (7a2b4151c1 on) are not in the proof.

## For you
1. S/t2-doc.patch: doc/modules/ROOT/pages/error-messages.adoc:162 and :740 (invariant 8).
2. W/build/tools/viper-tokens.jar is stale: built from a ViperTokens.java with hash ecaadd54.., the tree's is 287d7940..; lint_viper.py refuses
   in W's build until scripts/viper_tokens/build.sh (or bootstrap) runs. I did not touch W's; I built one in S/t2-lintroot.
3. A permission check refused one command of mine (it held an `rm` of the symlink S/t2-wt/build/tools inside `bash -c`); not run, not retried:
   the lint ran from the separate copy S/t2-lintroot instead.

counsel: not called.

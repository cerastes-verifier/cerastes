# counsel (Opus), S15 session 7, call 1: before Commit 11. **Proceed after the changes** (text only; no source change, no new proof, no new audit)
**Soundness first:** I found no wrong program that verifies, in Audit W's 197 runs on w4, your 18, or session 6's partial audit (227). Nothing here is the owner's to decide first.

## Changes before the commit
1. **Should fix, `orch/msg11.txt`: "The value is kept, unless a call .." is false for a heap owner.** Record 0078 line 154, the page and m8.md say that at `write` a loop writing a member of the same type forgets it. Say so.
2. **Should fix, record 0078 line 154, the same sentence.** "Kept while the loop holds less than `write`" does not hold for a `const` ARRAY member of an object that an automatic place holds, when the loop writes its element type:
   the place forgets it (session 6's g216, `check`; const_mem_loop_owns_array.c:6; memory.adoc, "A `const` array member .. is also forgotten"). Fail closed. Add the exception; your held/g2 shows only the object that no place names.
3. **Should fix, questions.md 1563: "the plan had neither form in its list" is wrong.** Plan §2, row W, lists a `const` leaf, "its `const` array members of scalars included: `c` on a local". The `const` form is in scope; only the plain one is outside.
4. **Should fix, m8.md, first two bullets of session 7:** say that the `const` forms went from `permission` to exit 3 with Part W. The second bullet has this too, and the brief does not name it:
   `held/src9/r9_const_c.c`, a right program (`c = make(); d = make();`, clause on `c` alone), is `permission` on old and exit 3 on w4. The status entry lists both.
5. **To run or see, then commit:** (a) `run_tests.py --check-headers` and `format.sh --check` on the cut tree (plan §6). The 26 `FAIL` lines in t2's first pass are all one header fault, const_mem_loop_owns_block.c without a twin;
   `block_keep.c` closes it, and later runs do not show it. (b) `run_contracts.py`, levels 1 and 2, for const_mem_loop_owns_guard.c: it has a `main` and is in sweep.lst, but I found no result (12 others: none stops).
6. **Staging:** the two retired pins' deletions go in this commit; `.codex/` and `AGENTS.md` stay out; no Claude trailer or session line (CLAUDE.md, over the harness's default).

## The tests (you asked me to judge the rest)
Every `const_mem_loop_owns_*` test on disk (42) and the doc example has a PASS in each mode it lists on w4, in a log newer than the file (t2/r/*/log, to 23:47Z). A file that test-mutator-2 edits after that needs its run again. From its report I want:
- why `negative/const_mem_loop_owns_array_slot_kept.c` was dropped: it reported L24 in c23 and L22 in c++20, `permission` both times (no soundness content, but an unstable line);
- the row it was for (the entry's marked row when a later slot holds less than the first) named as killed by another test, or listed with its reason. Audit W's z04 and z18 were refused at the entry, but they are not tests.

## The two deviations
1. **1563, the plain form: settled, (a) stands.** It now accepts right programs that ended in exit 3, so it has soundness content, and Audit W read it apart (29 programs on both builds, none wrong verifies). By my reading of lower.cpp
   (`written_array_roots`, `written_checks`): only the atom's own `acc` and `al > none` are dropped, and only where a live array place of a structure local holds that liveness; `live_perm >= al` at the back edge has no such guard.
   Must-fail tests exist (`array_only_inner_dead`, `array_only_null_dead`). Plan §7 says to pin a form outside §2, so list it as a deviation. No stop rule fires: no program in the tree changes by it.
   The alternative (b) would leave a §2 form refused, or need a condition that tells `const` from plain in the same row.
2. **g803 to exit 3: settled, accept.** Fails closed on both builds; the twin without `const` is exit 3 at ff9789120b; no test's verdict changes. The alternative, a refusal of its own, is new scope for M8.

## The plan's acceptance for Commit 11
- Two pins retired by §2's rule: met; same programs, both modes, a must-fail twin each. No other `expect:` line or golden changes in the diff.
- No loop that verified is refused: met. Of 19,889 programs only const_mem_loop_owns_block.c changes its Viper, and it passes; 7,516 refusals have identical tags, lines and texts.
- One proof for "first" and "final": accepted, since `git diff refs/tmp/s15-s7-w4` shows only four files under internal/. Audit W passed; its three should-fix are in the tree. No `inhale` or `assume` is added.
- 11L is not met yet. Until it lands, the branch's lint refuses Part W's Viper, so the state between 11 and 11L is no split point and no close. Mutation survivors before the row closes: agreed.

## Checked
In the sources: the diff of src, internal and doc; plan §1, §2, §3, §4, §6, §7; record line 154; the reports of Audit W, WL2 and il-analyst-W; the t2 logs; cmpreg, cmpref, unowned; your 18 programs and their outputs; the new tests' text (most of them).
From reports, unverified: the self-test's 12,432 identical files, Audit W's outcomes, `format.sh` and the doc build of 17:55 (both later than the last change of src and page). The outcome of orch/item8.sh is in no log: add one line to the state log.
## Needs
test-mutator-report-2.md (not written yet), and the guard.c sweep (t2/sweep4.sh appeared at 23:49Z, no result yet).

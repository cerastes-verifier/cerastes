# Counsel report 1, S18 session 2, after Step 0 (2026-12-27, 21:1xZ)

**Proceed after the changes.** Five points answered: 1 to 3 settled, 4 advice (the owner has already decided half B), 5 lists the gaps. Part U's design has nothing unsound. B1 and B2 block the joint check, not the coding.

**Blocking**
- **B1 (point 4). The join of half B with S18's Part H needs a read of its own before the check.** Both edit `src/driver/two_readings.cpp` and the end of `Encoder::run`; half B says "our gate stays the last" (its log, 20:25Z) and Part H's items are last gates too (plan §2 H3). Half B also moves the pin and `pp_events.cpp`, under the carriers Part H was measured on (T-H2, T-H3). A refusal lost here verifies a wrong program. Needed: Opus, about 45 min, on the merged gates and `two_readings.cpp`; and every must-fail pair of Part H and of half B's Commits 1 and 2 on the JOINED binary.
- **B2 (point 5). No briefing yet covers landing and the mutation lane** (list in 5). Write `test-mutator-2` before drafts become tests.

**1. Question 1737 (root face). Fails closed. Settled: (a), and (c) as a line at the close.** Log: "1737: the root variable's own `unfold` keeps 0071 item 6's text; M8; pinned with its way out."
- Why: the guard only decides an exchange. The plan's §1 "Not built" names the root, and 1712 allows "M8 or a question". (b) changes about 17 programs, which is a §6 stop.
- But 1712 and item 19 give as reason "an unset variable starts at `null`; the freed and the unassigned forms verify". `root_alias.c` shows that reason is incomplete. Correct it in item 19's "Not built" (table T-R allows it), and tell the owner at the close with (b)'s cost: he usually takes the wider option where a user meets a hole.
- Run the way-out twin (`if (have) { v = n->value > 0; }`) before the page names it; no run of it is on disk. The page must also say that a chain does not escape this: with `n = o`, `have && n->next->value > 0` still opens `o` through the root's step. `page-u.adoc` has no line on the root.

**2. Decisions on Part U. No soundness content. Settled: all four stand, none goes beyond what the tables may revise** (1 and 3 from T-U1; 2 from T-U1 and T-U2's D1; 4 from T-U2's D2, where you chose against the agent's advice, rightly).
- Decision 4 is right in every case you ask about. Leaving out a conjunct only weakens `C`. Where `r != null` holds, the dropped conjunct is true; where it fails, the guard is false anyway. Two places: one left with nothing makes `C` absent, which equals `true || X`. Longer chain: same root, same first conjunct. Negation, or the left of `||`: `split_condition` runs first, so `!(n == NULL)`, `!!n` and `n == NULL || ...` arrive as "not null"; a test inside an unsplit `||` stays whole.
- I read the encoder as it stands now (`encode.cpp` about 44726 to 45100): `split_condition`, `says_root_not_null`, `chain_when` and the extent do this. A negated `&&` and a positive `||` are correctly not split.
- Test each: `n != NULL && have && chain`; `n == NULL || !have || chain`; `!(a || b) && chain`; and `n != NULL && chain` with today's text byte for byte.
- `int k = 1, v = k && chain;` now gets a `C`: move it from "pinned as they behave" to must-verify in `test-mutator-1`.

**3. The base. Settled: keep 7069d73016.** `main` is contained. Your brief is out of date: S15 logged Audit J as PASS at 21:01Z (231 runs, nothing blocking); only the check is open. Conditions: merge, never rebase; a code change there means a new baseline before Commit 3's proofs; `main` does not move to `s18` before your own check is green; the status entry names the deviation. Your own baseline is not finished: `base/steps.txt` holds only `st`. No proof before `ALL`.

**4. The one check. Advice.** Half B is settled by the owner: "yes" to 2031, option (a), "if Commit 2 is in time; else (b)". So take it, but only if all hold at your 02:30Z cut-off: Commit 2 committed (at 20:52Z it waited on a failing self-test), its merge with f7956220ce proved, B1 done. Otherwise start without it. Do not wait: S15's merge proof took about 40 min and its check is expected to take about 3.5 h, so a 02:30Z start of the proof ends near your 10 h mark (06:55Z).
Your list is right. Add:
 a. Three-way comparison as S15 did: joined against each side's own binary; and `uncond.py` over the joined output gives the output without Part U byte for byte. That also shows whether a new test of theirs gets a `C`.
 b. Self-test floors = base 5867/1841 plus each side's additions, computed beforehand.
 c. Both whole lint suites and `lint_mutate.py` on the merged lint (M4.5e3 edits both files too), not only the lint over the output.
 d. A short Opus read of the merged `lower.cpp` and `check.cpp` (Part U with M4.5e3), as Audit J was for S15; `run_contracts.py` levels 1 and 2 over all new verified programs with a `main`.
 e. With half B: bootstrap of both EDG builds, the edg-smoke and golden tests, each moved text attributed to the pin; the fork commit 27b2162025 brought to clang4 by bundle, and "push the fork first" in the owner's steps.
 f. Rehearse the join in a scratch tree while Audits U and UL run. No code change after the merge that is checked.

**5. Missing from the briefings** (should fix, but for B2)
- `viper_mutate.py`: `C` := false, dropped, negated (only in your log), and the background lane after Commit 3. `C := false` passes all three existing programs, so the moved-tail shape must be in the must-verify tests.
- Landing: the `git mv` flip, `run_tests.py` in both modes, `run_contracts.py`, `build_docs.sh`, `static-stages.sh`, `format.sh --check`, the plan's end-to-end list.
- The root pin and its twin; the tests of point 2; a run of each way out that `page-u.adoc` names.
- Audit U, item 4: add a holder's chain read inside a loop or a lemma after a conditional read before it (`v = have && s->head->value > 0; while (...) ... s->head->value`): item 18 opens nothing there, so it may have relied on the opening. I infer this; T-U2 did not look for it.
- The page: plan's `memory.adoc` 3104 to 3109 has moved; find the passage by its text.
- Note: `AGENTS.md` and `.codex/` appeared untracked in W at 16:09 local. Not in your log; keep them out of snapshots and commits, and ask whose they are.

**Checked:** plan §0 to §6, item 19 with its diff, both table reports, all briefings, the live diff of `src/vir`, `encode.cpp`'s Part U and `lint_viper.py`, T-U2's `results.txt`, the logs of S15, M4.5e3 and half B. **From the brief or reports, unverified:** `root_alias.c`'s `permission` (no output saved beside it), "older than 1210", "about 17 programs", "no function in common" with M4.5e3.
**Needs:** the saved output of `root_alias.c` and of its way-out twin, both modes; whether 27b2162025 is pushed.
**Sent back:** none. The owner's: only 1737's line at the close.

# Counsel report 4, S15 session 5: before the close (2026-12-29, 00:11Z to 00:17Z; nothing run)
**Proceed after the changes.** 5 questions: 4 settled or advised here, 1 item goes to the owner (how a source repair after a red check is checked). [R] read, [I] inferred.

## 1. Sentences against the sources (status-draft.md unless named)
1. **Should fix.** "Expectations changed: 1540's and 1545's alone" is false: 1550 changed `forall_member_reject_forms.c` (L22 to L42) in `c4a243abbb` [R]. For the joined tree name the others' too (2035 four files, 2037 one line, M4.5e3's retired pins, the C++ goldens), by pointing to their entries.
2. **Should fix.** "Then `b6ab059196` joins ...; its proof: 38,660 identical, 20 differ" is the proof of **`c33f817a17`** (GATES-J.md title), without M4.5e3's session 5. `b6ab059196` has gates only; its Commit 7 was compared with `c4a243abbb` on its own branch (commit message). Nobody has compared the Viper of `b6ab059196` itself. See 5.
3. **Should fix.** "Part M's last runs 504 and 104": the 504 ran on **m3**, which then failed its audit; only the 104 ran on m5, the source that landed (test-mutator-b reports 2, 3). Say so, and that the check is the first prover run of the rest on it.
4. **Should fix.** "3,292 runs of tests against their `expect:` lines" are `const_*`, `str_result_*`, `forall_*`, `pure_*` only (1,770 files); "the merged lint" is 6,165 self-test files and 245 Viper files, not the corpus (gates-b6ab0591/).
5. Note. "no program changed ... its refusal" stands beside "two rewordings of Part P" in Proofs: write "no refusal its tag or line".
6. Note. `run_contracts`: "37, none stops" hides that at level 2 g++ built none of 21 of Part M's 34. Join proof of `c4a243abbb`: besides new tests, `const_mem_reject_forall.c`'s text and 1550's flip are neither side's.
7. Should fix. Part P's "21" and "90" new tests: `76ce1aea34` adds 20 positives and 81 files under `negative/` [R]; use these, or say what else is counted.
8. Note, handoff, stale when `main` moves: §1 Pins (EDG is `9613577df0`), §1 CI and §2 step 1 (the macOS cast is in the joined tree [R], no macOS build has shown it), §2 steps 5 and 12, §8 ("one is coming"; 2043 is answered (a)).
Agree with the sources: 37,672 / 11,894 / 7,100; 41 and 157 (Part M); 120 programs; 57 runs; 3,490 + 231, 3,563 + 233; floors 6,165 / 2,005; 2,284; Fable's two calls; counsel's four; 16 join tests.

## 2. Acceptance
- Met on paper: Commit R before code with the advisor's read; T-M and T-F recorded; Audit M, ML, D; Commit 9; "As built" 7 and 8; Fable's calls by name; the row open by 1546 in `plan.md`, handoff and record.
- Open: the check's line; NOTRUN; CLEAN per machine: the old computer "not used"; clang4 lane `~/cerastes-s15`, container `s15-check`; here `watchdog.sh` (pid 787933, a 14 h timer, still runs), `check/wt`, `c7m5-wt` (6.9 GB) and the snapshot worktrees, `refs/tmp/s15-*`, the unit and slice.
- **Should fix, no test holds the gate.** I find no test in the tree with `__typeof__` or `decltype` over a `const` member; `typeof_const_member.c` lies only in `internal/pending/`. After the move nothing red would show if C7 lost Part M's case. Not tonight (it would change the checked tree): name it as the first item of the next session with a check (M4.5e1f's, with `m4.5e3-texts`).
- **At the commit:** never `git add -A` or `commit -a`: the worktree's `third_party/edg` stands at the OLD pin `27b2162025`, so it would move the gitlink back; `.codex/` and `AGENTS.md` are not yours.

## 3. What the owner must be told, in this order
1. Moving `main` is his word: five sessions; the check's line; what was not run (macOS, GitHub).
2. **1547** first (rule text, taken by the 15-minute rule, for an unsound contract), then **1548**, then 1542 to 1544. The cost to a user of 1547/1549: a header with `owns(*a)` over a type with a `const` member needs a clause for each.
3. Trust: a C function without a body is believed; two unsound contract forms were found by reading, one after the Fable audit had passed.
4. What stays unsound and is known: 2043 ((a), next C++ library session), the contract that contradicts itself (handoff §5). C++ on Linux now reads libstdc++: that can change what a user sees, S15's "nothing to change" does not cover it.
5. The order "M4.5e1f session 2, then S15 session 6"; session 6 has no plan (short planning, or his word); push vlibc before cerastes.

## 4. If the check is red (advice; the last line is the owner's)
- **No new check:** a run lost to the time or memory limit (alone, same commit; precedent 1978: a check that is not green for this was accepted by the OWNER, so report it as such); a lane fault (run the part again); a test's own fault outside its `expect:` lines (that test, all modes, `--check-headers`, and the lint of its new Viper); docs, lists, paths, format (the part `static` again, whole). A red stage skips the later ones: rerun the part to its end, never only the red stage.
- **The lint refuses a right text:** first show that the text is right; then both lint suites whole, the lint over ALL Viper and the self-test files (regenerate, no prover), one Opus read. No prover run.
- **Harness or `check.sh` changed:** every part whose results it judges.
- **Stop, `main` does not move:** a must-fail that verifies, a verified test that fails or ends in exit 3, a refusal gone, any `expect:` or golden. A wrong program that verifies goes to the owner at once.
- **Any change in `src/`, `include/`, vlibc or EDG: the owner's.** The plan asks for the check after the last code change. The option to put to him: regenerate all Viper, maps, self-test files and refusals; the prover's results stand where the bytes are equal; the prover runs on every file that differs and on the new tests; `static` and `run_selftests.py` whole. Default without his word: the check runs again.

## 5. A last read before `main` moves: yes, small, of one pair
**What bounds it [R]:** `src/vir`, `src/viper` and `include/` are identical in `fae29c0296` and `b6ab059196`; the C++ library's and M5b's work is in `src/backend` and `src/driver` alone, and by a function-level comparison of `encode.cpp` M4.5e3's new hunks share no function with it.
**The gap [R]:** Audit C (Fable) ran on `f342c6c4a5` over `27a4e52605`, **a base without Part M**; Audit J read session 4's join, before Part A1. So "a count read from memory" over a **`const` member** (`cerastes_forall(nonneg, s->items, s->n)`, `const int n`) has been read by nobody, and no test of Commit 7 has such a member. My reading of the encoder, checker and lowering finds no hole: a contract that nothing checks refuses the read (`unplaced_const_read` and `const_leaf_read` both walk a quantifier's arguments), elsewhere it takes the rows of any read [I].
**Owed, both blocking for the move, not for the check:**
(a) one Opus audit of that pair (Audit J, a like scope, took 42 minutes): the count as a `const` member of a local, a by-value parameter, a global, a heap block; in `requires`, `ensures`, an invariant with a call that takes the half and does not restate, a `check`; a contract without a body; each with a wrong twin. It can read now; its prover runs wait for the local parts to end.
(b) the regeneration of `b6ab059196` against `S/j` (Viper, maps, self-test, refusals; no prover; the same for `c33f817a17` took 23:29Z to 23:48Z at 16 jobs, refusals to 23:50Z). Expect 0 differences, new files only, and the three approved texts of Commit 7. M4.5e1f waits for this baseline anyway.
Not owed: a read of all five sessions as a whole. `c33f817a17` had no reader either (M5b read `bc7d58b7`, which has no S15), but its byte proof, 1,378 operand rows and 44 typeof forms cover the one pair known to interact.
**The alternative:** move on the green check alone. The check runs the tests there are; none has this pair, so green would say nothing about it.

**Checked:** the state log, the audit, proof and test reports named above, the diffs of the five commits and the joins, the code of 1547/1549 and of Commit 7. **From reports:** every run's result. **Needs:** the check's result; the other sessions' closing texts, unread here.

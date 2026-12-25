**Proceed after the changes.** Four answered, none sent back. Two things stand before Commit 1: R1's report (not on disk at 03:50Z) and three wrong sentences (B2). No code change is asked for by me.

**Q1, the acceptance.** Met but for Audit KL, which stands on R1.
- *K and N programs, both modes:* met. `test-mutator-c/run1/run.log`: 402 passed, 0 failed, rc=0, c23 and c++20, on W/build of 21:57; `src/` is the same in k2, k4 and W [diff read].
- *`unwand.py` exact:* I ran it again on the files on disk: regeneration 16086 compared, 6 files of T-K's 3 programs, NOT explained 0; self-test 5282 compared, 2 changed, NOT explained 0. The two files only in the new side are Commit Q's test. `rejections.txt` identical; all 6088 raw texts identical once the worktree's path is taken out.
- *No `expect:` line:* met. The one existing test touched (`own_list_loop_walk_keeps.c`) changes comments only. No golden, no emitted `inhale` or `assume`, no EDG or option change. `selftest_cases55.inc`: counts and indices only.
- *A twin or a listed reason per row:* met (test-mutator report 2, the 12 `s14_*` fixtures, `s9.md`). The mutation lane has NOT run; the plan puts it after the commit. The two-link tree form of the nested-block row is long tier only: list it in the status.
1. **B1, blocking: R1.** KL's verdict was "not clean" and `w_r` came after Audit K; only R1 reads both fixes. Commit if R1 has nothing blocking. A lint-only fix needs the lint tests and the lint over `k2/vpr` and `k2/st` again; a `src/` fix needs the regeneration, `unwand.py` and the walk tests again.
2. **Note, later parts' code:** `with_head_unfolds`, `with_step_unfolds`, `with_keeps`, `Stmt::keeps`, `more_checks` (Parts C and F) have no caller; `check.cpp:8662` refuses a clause. Harmless; one line in the message.
3. **Note, the page:** `doc/modules/ROOT/pages/memory.adoc:3108` still says such a loop is `leak`. The plan gives the pages to Commit 4; name it as owed in the handoff if session 1 is merged first.

**Q2, the record and the notes.**
4. **B2, blocking (documents only):**
   (a) `questions.md` 1417: "nothing that failed can verify by it" is false: `c4_limit_null_outer.c` failed and now verifies, which was the aim. Write: "where `w_r` is false the walk has made no wand since the last reset, so skipping the give-back loses nothing; a wand held all the same meets item 6's rows". Put the same half sentence in record item 9 or 14: item 14 does not argue `w_r`.
   (b) `encoding.md:2475` and `lint_viper.py`'s two comments still say `viper_mutate.py` "on the twins" is the check of a give-back's place. Audit KL (S1) refuted that; record item 13 and `s9.md` have the right text (must-verify tests, item 6's rows, walk classes). `encoding.md` also lacks the new rule "only leak rows from the first leak row on".
   (c) `s9.md`, "Rows that no source program reaches (Audit K; since then the walk classes ...)": reads as if the lane had run. Say that it is owed after Commit 1.
5. **Should fix:** `s9.md` omits three admissions of lint-owner-b's report 2, section 3: a second give-back in another block; a landing's give-back dropped; the fold rows that name no predicate (KL's 48).
6. **Should fix:** 1420 states as a fact that the cost is the number of paths; `m8.md` says "inferred, not measured". Use `m8.md`'s wording.
7. **Note:** the record's Status should name the changes made after filing (items 2, 3, 6, 7, 8, 9, 13; Audits K and KL). Otherwise the items agree with `lower.cpp:22884-23250`: ghosts, resets, step, guard, K1's row, backstops.

**Q3. Both yours; settled.** *1420, no soundness content:* not taking it changes nothing; the plain form broke two correct programs and the slowest twins gained nothing. *1417, fails closed before and after:* the record allows a revision by Audit K, so no new advisor call is due. Conditions: R1 clean on `w_r`; list it as a deviation; name it in Audit F's brief (plan §3). Not taken: leaving it for M8 (exit 3 on an ordinary counting loop).

**Q4. Right. Fails closed, blocks nothing.** The insertion would change the Viper of existing functions with such an `ensures`, so it is the owner's; default: leave it to M8. It is older than S14 (`call_site.c` on base0, both modes). `questions.md` already points to handoff §8, which has no entry yet: write it at the close in full (fails closed first, both options with their consequence, the recommendation, M8).

**Checked:** the diff HEAD to k4 (documents, small sources, lowering of Part K), both audits, the logs named above. The message has no trailer and its numbers match. **From reports, unverified:** lint and self-test counts, `run_contracts`, Audit K's runs.
**Needs:** R1's `report.md`; the summary line of `static-stages.sh` on k4 (`static.log` holds only its last stage, clean).

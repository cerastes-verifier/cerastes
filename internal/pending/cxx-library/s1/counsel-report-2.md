# Counsel (Opus) report 2: the checkpoint before Commits 2 and 3 (saved by the orchestrator from the hand-back)

**Counsel 2. Commit 2: proceed after changes 1 to 6. Commit 3: proceed after Commit 2 and change 7. Four questions answered; two unsound leftovers sent back for the owner.**

**Q1. Missing or misplaced**
1. **Blocking, C2.** Two results are open: Audit P3 (no report on disk) and proof-final2 (regeneration done, 25 missing as in the known source-fixture set; texts still running). `tools/cmpfinal2.py` rule (4) matches only `__vlibc_noexcept_as(`, the old operand form. The final headers have the plain word, so quoted lines will show as UNEXPLAINED: fix the pattern, do not wave them through.
2. **Blocking, C2.** `0001-toolchain-pins.md` has no entry for the new vlibc pin (precedent at 365; CLAUDE.md: "change a pin in both"). Order: commit on `cstdlib-forwarder`, fast-forward vlibc's `main`, then the gitlink and `trusted_contracts.txt` in the same commit. The handoff says to push vlibc before cerastes.
3. **Blocking, C2: an unsound leftover nobody was asked about.** `v7.cpp`, `v7b.cpp` (`#define __need_NULL`, then `<cstdlib>`) verify `r == 1`; all three libstdc++ binaries give 2. Behind `<cstdlib>` this is new with part P (P2: c1 refutes it).
   - Give it a question number and push it now; C2 need not wait for the answer. Default: stated, fixed in session 2.
   - Candidate fix, unmeasured: push/undef/pop of the `__need_` names and `_SIZE_T` around the shim's `<stddef.h>`.
   - 2146's "nothing of the shim defines a macro of the platform's any more" and 0083 4 (c)'s "leaves no macro behind but its guards" are false. (e) names `NULL` only, but P2 also had v6 (`__need_size_t` vanishes) and v12 (`#undef _SIZE_T` undone). Add a clause to the page.
   - The fingerprint cannot see it: `RESERVED_FIRST` (148) is added only before each C header, never after `<cmath>`. Add those forms with an ALLOWED entry, or say so in the record.
4. **Blocking, C2: 2147 is not wholly yours to settle.** Suppressing #541 is fine. Its second half (ns4, ns5, r1 verify against g++) is unsound: the owner's, own number. It can go in the same push.
5. **Should fix, C2.** 0046 item 3 (136 to 141) still says #541 is suppressed only in the header check and that vlibc's redeclarations lack `noexcept`. Both are false now.
6. **Split by hunk, not by file.**
   - `verify_main.cpp`: C2 gets the #541 line and its comment only (p-v4 has exactly that).
   - `verifying.adoc`: C2 gets the `<cstdlib>` bullet and the names/guards list; C3 the `-I` row and `user-header-passed-by`. `error-messages.adoc`, `encoding.md`: C3.
   - `questions.md`: C2 gets 2130, 2137, 2139, 2141, 2144 to 2147, which 0083 cites; C3 gets 2138, 2140, 2142, 2143.
   - `installation.adoc` 301 is already true: no edit; log that.
7. **C3, order confirmed.** It needs part P's vlibc (34 subtests fail on the old pin). The diagnostic, `STDIN_ONLY_TAGS` and the test class must land together. I see no `check.sh` stage red between the two commits, by reading only.
8. **Note.** Stage by explicit path: `.codex/` and `AGENTS.md` are untracked and not on your lists.

**Q2. No existing `expect:` line or golden changes.** I read every removed line in the tests and self-tests.
- The guard test changes only `mode` to `c-only`, as approved (2120).
- One committed list does change: six lines of `trusted_contracts.txt`, `NULL` to `nullptr`. 2146 (a) named them, but by the 15-minute rule, so list it for his review.
- `DEFAULT_COMMANDS`: agreed. Plan §3 puts the fingerprint in the static stage.

**Q3. Enough, with additions.** Log the skipped pool as a deviation from plan §6, owed to the full check. If the session stops between the commits, C2 needs its own pool. Run each set on a clean checkout of the candidate, not in W: W holds both commits, and its `build/cerastes` is from 01:41.
- **C2, add:** `vlibc_tree.py check`, `vlibc_contracts.py check`, `shim_fingerprint.py --all`, all of `tests/vlibc`, `--check-headers`, the docs build, `test_run_selftests`, and the 11 vlibc classes of `test_run_tests.py` (the skipped-header test included).
- **C3, add:** `UserHeaderPassedByTests`, `RealTagCoverageTests`, `TagCoverageTwinTests`, `SystemIncludeRouteTests`, `WiringCheckTests`, the existing two-readings tests, `check_paths`, the docs build.
- **Full check:** the clang4 lane has never taken an unpushed vlibc commit (check report 1). Try that bundle first.

**Q4. Handoff order**
1. **To do:** push vlibc, then cerastes. **2128** blocks session 2's Commit 3.
2. **Open and unsound, his answer needed:** items 3 and 4 above; **2142** (clang, no `-I` needed); **2143**.
3. **Unsound, stated, never asked:** a user's `locale.h` with `-I` under `-O2` (Audit Q3, N3; the likeliest in ordinary code); `-I` of clang's own directory given to g++; macOS's `#ifdef memcpy` (by reading only, never run).
4. **Decided by the 15-minute rule, his review:** 2145 (unsound until session 2), 2137, 2141, 2144, 2146, 2130. Say that 2141, 2144 and 2146 change vlibc beyond 2116.
5. **Fail closed, last:** r2 (#536, accepted before part P); an absolute path below a non-ASCII directory (exit 3); a killed driver leaves its readings running.

**Checked:** the plan, state log, audits P, P2, Q3, the diffs of W and vlibc; p-v4 against HEAD; frozen vlibc equals the worktree's; final2's `src` equals W's; the v7, v7b outputs and binaries. **From reports, not rerun:** test-mutator's and B4's runs, the mutants, proof-final. I ran no build, test or prover.
**Needs:** Audit P3's report (with v6, v12 on p-v4); proof-final2's comparison after the pattern fix. A new wrong program in either reopens Commit 2.

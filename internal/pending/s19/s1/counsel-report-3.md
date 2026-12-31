# counsel, S19 session 1, report 3: checkpoint before the close

**Proceed after the changes.** Three must be made before the close-out commit (1 to 3), all in documents. No committed code is in question, and neither commit needs amending. Your four questions are answered. One matter stays the owner's (finding 4).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s1, R = W/internal/decisions/0086-repairs-at-calls.md, N = W/internal/notes/s19.md.

## Before the commit
1. **Blocking: record 0086 does not hold the owner's 2235 (c).** The brief says it does; `2235` occurs nowhere in R.
   - Item 8 (a) and (c) open the positions without exception, and item 8 (b) opens the left of `||` "in every place where a quantifier may stand". The record wins over the plan, so a session that builds from it lets in the six wrong programs of Audit Q's item 8.
   - Write into item 8: a quantifier over pointer elements is refused in every position that (a) to (c) open, with a rejection test for each. Add a line to "Not built" that points to `s10.md`.
   - In the header, "The owner's answers: 1528 (a), 2200 (a), 2222 (a)" lacks 2227 (a), 2235 (c) and 2236 (a), and "For his review" stops at 2225. Add 2228 to 2232, 2234 and 2237.
   - Audit Q's note 3 (members, and arguments that read memory, stay refused in a `do ... while (0)`) belongs in item 8 (c) too. N lists it for session 2; it is one sentence now.
2. **Blocking: N says something false about the comparison base.** N, "What is left on disk", says that only the 2236 tests are missing from `a2/`.
   - None of the 43 test files that Commit 1 adds is in `S/a2`, and `static_local_ext_block_borrowed_content.c` stands there in its old, long form. Part B's "byte for byte" comparison would show all of these as differences.
   - Write: session 2 first regenerates the committed tree with Commit 1's build (no Silicon) and compares Part B with that. `a2/` stays the check for the 19,893 older files.
3. **Blocking for a cold start: N and its reports point at files the cleanup deleted.** `S/tests-b`, `S/t0`, `S/q3`, `S/lane-runs` and `S/lint-tools` are gone.
   - The flip commands in `test-mutator-4-report-1.md` copy from `$S/tests-b`. N must say: use `internal/pending/s19/s1/tests-b`.
   - Table T-0's own programs for Part C are lost: the E2 pairs with their generator, and `e6_cond_index.c`. I found no copy under `internal/` or S. N must say that they are to be written again; the outcomes are in `test-mutator-report-1.md` and `-2.md`.
   - The files that `part-b-shapes.md` names are gone; the self-test writes the `fqp_*` ones again once the patch is built.

## Should fix, same commit
4. **The older hole is in `status.md` and `s10.md`, but not in the handoff.** It is not fail-closed, and handoff section 5 lists such gaps. The owner chose (c) "until (b) is decided", so (b) is undecided and his. Put one sentence in S19's passage and name it in your last message. Do not default it.
5. **The handoff contradicts itself.** Line 11 still says "Not started: the four rows of M4.8". Step 6, which you edited, says that the new worktrees have no build and begin with `--build-only`; your deviation 1 shows that this fails in a new worktree, and `s19` has a build. The file is 3 bytes under 40 KB, so trim S19's own text; "M4.8's four rows: section 3" is shorter than what stands there.
6. **N lacks five facts:**
   - The rebased patch was never built. Audit Q read snapshot `b2`, and the 66 tests ran on `b1`, both on Part A's first text. After the merge: build, self-test, then all 66 again.
   - Both Fable calls of the row are used, so every audit left is Opus.
   - 2233 without an answer means (a); with (b) it joins Part C.
   - `AGENTS.md` and `.codex/` are not ours: commit by path.
   - The next free question number is 2238.
7. **Three checks have no evidence. Run them or record them as owed:**
   - The final lint over the Viper of Commit 1's 43 added tests and the shortened one. The 26,132 files are `a2`'s and hold none of them. No Silicon.
   - `run_contracts.py`, levels 1 and 2, on `const_stat_struct_lend_live_keeper.c`: newly verified and has a `main` (plan section 7). The log names only `call_ten_pushes.c`.
   - S19's section in `internal/encoding.md` (plan section 2): neither commit touches the file. If it goes to the row's close, list it as a deviation.
8. **`status.md`, two wordings.**
   - "all 494 with a cap run now": 480 have a cap; 494 is "with a cap or new", as the record says.
   - The 793 ran on Part A's first text. The final text has 785, and the eight programs that changed ran again.

## Questions
**1. Claims.** No soundness content. **Settled:** the numbers hold except as in 7 and 8.
- *Proof:* 15,106 + 4,787 = 19,893, 0 failed; 7,516 refusal runs; self-test 6,239 and 2,012 (`edg-backend-4-report-2.md`).
- *Times:* 17 to 18 s, 15 to 16 s and 14 s (`test-mutator-3-report-1.md`), on a loaded box.
- *41 new tests:* right: 43 files added less the two renamed; it includes the long form.
- *26,132 files:* right, 19,893 + 6,239. The run ended with exit 1 for one line, a missing MANIFEST in the self-test folder, and 0 findings.
- *Commit messages:* the first one's "494 self-test programs" is within its evidence. Neither has a Claude trailer.

**2. Cold start.** No soundness content. **Settled:** yes, after 1, 2, 3 and 6. The patch is tracked, applies to HEAD (I ran `git apply --check`) and has the stated size, +861/-181. With Audit Q's report, `tests-b/` and `probes/` it suffices for Part B.

**3. Stale text.** Beyond finding 1, only handoff line 175, "394 is pinned", which is now "mended in part (0086)". It is outside your passage: leave it to the join or change those words. Record 0081 line 247, `m8.md`, the Memory page, `questions.md` and the two tests' headers are right. `annotations.adoc` still refuses the new positions, which is true until Commit 2.

**4. The cut paragraph.** No soundness content. **Settled: no objection.** Its answers stand in `questions.md` (1528, 1529, 1971 and 1706 to 1710 at lines 4945 to 4952; 1980 at 4634), and it is listed as a deviation. `s20` and `m4.8` changed the line next to it, so the join meets a conflict there anyway. The alternative, keeping it, breaks the 40 KB limit.

## Checked
In the sources: both commits' file lists and messages; `src/` and `include/` equal snapshot `a2`; the only `expect:` lines removed are the two of 2236; no golden file changes; no added line in `src/` has `inhale` or `assume`; the uncommitted diff; the plan's sections 2, 3, 7 and 8; the reports named above; `s20`'s, `s21`'s and `m4.8`'s handoff diffs. `S/a2-wt` and `S/base-wt` are the only S19 worktrees left, and S is 5.3 GB.
From the brief or the state log, unverified: the owner's two answers; the 24 passes of the six 2236 tests; the header, format and docs results; the cleanup on clang4; that `part-b.patch` equals `b2`. The status entry's disk figures for this workstation and its remark on zombies are not in the state log.
I ran no build, test or verifier.

## Needs
Nothing for the close. If a check of finding 7 is run and is not clean, send me its output.

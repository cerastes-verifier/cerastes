# Counsel call 3 (Opus, 2026-12-29, 20:59Z to 21:07Z): Commit 10L and the close of S15 session 6

**Verdict: proceed after the changes.** I found no wrong program that verifies, and nothing for the owner unless a run in A2 verifies. Four questions answered, none sent back.
- **Commit 10L** may be cut after A1 to A4, without waiting for the mutation lane.
- **The close** may not come before the lane is judged, or is recorded as owed with its files kept (B1).

W and S are as in the brief; P = W/internal/pending/s15/s6.

## Question 1. What is owed, or said without evidence

**Before 10L**
- **A1 (blocking, short, no prover). The final lint has not read the last tests of Part E.**
  - The plan's §6 asks for "the lint over the part's Viper" before 10L.
  - `lint-owner/r4/final.list` (3,587 files, 0 problems, 15:17 New York) holds none of `b1-vpr`. By name, 19 of the 20 tests of test-mutator-4 are missing. Their Viper was linted at about 14:38, before the lint's edit of 15:09. Audit EL3's list has only 6 of those files.
  - Run `lint_viper.py` with `CERASTES_JOBS=1` over the Viper of every `const_mem_arr_*` and `const_mem_forall_global*` test as committed, and of the page example.
  - The older corpus is covered: all 581 base texts with a freeze method or a `const-leaves` word are in the list.
- **A2 (should fix). Two tests the plan names are not in the tree, and no draft says so.**
  - Plan §4, test-mutator: "the two drafts of `internal/pending/s15/s5/later/`". They are `const_mem_caller_share_gap.c` (`permission` @ L24) and `const_mem_return_row_gap.c` (`permission` @ L20). `t-f.md:56` says "copy as they are".
  - No test has their `Pins:` text. The nearest, `const_mem_lend_reads_keep.c` and `const_mem_heap_keep.c`, pin the exit of a local and `free`.
  - Run both on frozen e2 through `rt.py` (4 runs) and land them with the lane's tests, or list them as a deviation owed to session 7. **If either verifies, stop: that is unsound and goes to the owner.**
  - `e2.c` is done (`const_mem_forall_global.c`).
- **A3 (should fix). `msg-10l.txt`.**
  - "and so is a run that names no class" is wrong as it reads. Only an empty `--classes ""` is an error (`lint_mutate.py:8189`). Without `--classes`, a run with no mutant still ends with 0 (`:8232`; EL3's N1; your own `s9.md` says so). Write "and so is an empty `--classes`".
  - Add to "Late freezes" that the second rule judges a text and does not see a tool that freezes late (EL3's F1).
  - `@@BODY@@` is still open.
- **A4 (note). The cut tree.** `pre10l/` ran in W. Repeat the format and header checks on the cut tree (plan §6). Stage by path: `.codex/` and `AGENTS.md` stay out.

**The suites are complete.**
- Viper: 1,211 + 1,210 + 1,210 = 3,631 tests, one failure. Its test was repaired at 15:43, after that suite ran; its class (69) is green, and EL3 read the repaired file by hash.
- Mutate: 80 + 159 = 239. Piece 2 of 12 is covered by its first run (17 dots, tests 0 to 16) and by `rest.0` to `rest.6` (tests 6 to 19, all OK; `rest.4` ended while I read). `shard.py` 987257 only repeats tests 17 to 19.
- The hashes in `suite3/inputs.sha` equal the scripts now in W.

**No `expect:` line changes in the diff.** Commit 10 removes the five planned pins alone.

**Before the close**
- **B1 (blocking for the close). The mutation lane.**
  - Handoff §7 lists "the mutation lane" among the things that are met, with no mark. At 21:04Z `progress.log` had no `DONE`, and `test-mutator-report-5.md` did not exist.
  - Plan §6 wants every row of §3 killed by a named test or listed with its reason. The judge works in S, which the cleanup deletes.
  - Either wait for report 5, or write "owed to session 7" in handoff §3 and §7 and in the status entry, and keep the files of question 4.

## Question 2. Numbers and claims to correct
1. **Status, `run_contracts.py`: overstated.** "Levels 1 and 2, over 19 programs: none stopped or differed" is not what the logs show. Level 1 compared 17 (2 do not link). Level 2 compared **4**: 13 were refused by the compiler ("a value parameter used in a postcondition must be const") and 2 do not link.
2. **Status, audits: EL3 is missing** (Opus, PASS, F1 taken). Handoff §7 leaves it out too.
   - `@@EL2FIX@@`: S0 and S3 closed; S1 and S2 closed for an edited text only; S4 closed but for N1.
   - `@@COUNSEL@@`: three.
3. **`s15.md`, "What ran on it": 6,230 self-test cases, not 6,228.** `w1-logs/st.log` ran on the tree that `tree.diff` gives. 6,228 is from before the two `noinit` cases.
4. **Handoff §5, "three late-freeze forms still pass and fail open": out of date.** `s9.md`'s last section now says: a late freeze with only stores into non-`const` members in front, and a tool that itself freezes late.
5. **Handoff §4, `stopours.sh`: another session cannot use it as written.** `OURS` is fixed to worktree `s15`, so it refuses every other group. Say "copy it and set `OURS`".
6. **`m8.md`: "question 1560, open to the owner"** contradicts handoff §8 ("None is open"). Write "for the owner's review".
7. **`s15.md`, "From M5b keep-written": "Still unmeasured: .. arrays of structures"** is out of date. You ran `rerun.sh` on e2 (86, then 90 accepted).
8. **Handoff size:** 39,991 bytes before the marks are filled; each `@@10L@@` adds 3. Trim if you read 40 KB as 40,000.

Confirmed against logs or git: 39,466 / 12,402 / 7,494 and the one reworded text (state log); 6,216 + 2,012 (state log); 196 and 38; the page checks; the 900 s outcomes of `m01_bad2`, `m01_bad5`, `m02` and `z01`; Commit 10 adds only `selftest_cases117.inc` to e2's `src/`; `main` and `origin/main`; the kill, which the C++ library session's own log also records as its own.

## Question 3. Can session 7 start cold? Yes, after four additions
`git apply --check` passes for `tree.diff` on W and on HEAD, and for `lint-w.diff` on W as it stands (that is, on 10L; check it again if the lint changes). `g321`, `g803`, all of `p7`, `run.sh` and `sum.sh` are in the archive. Add to handoff §3 or `s15.md`:
1. **The baseline comes first.** `unowned.py` and the refusal comparison need a base tree, and S/base is deleted. Step: `baseline.sh` on the 10L commit, before the patch is applied (here the regeneration took 1,041 s, then the refusals).
2. **Re-point `run.sh` and `sum.sh` of Audit W too.** They call `S/tools/memrun` and `S/frozen/<name>`.
3. **Commit 11 also edits record 0078.** `tree.diff` does not touch it, and item 10 still says "Until Commit 11 such a clause is `permission` at the entry, as today".
4. **Five `p7` programs need a body for `curr` first** (exit 2 at line 9), as do the unrun ones that use it. It is in the partial audit's list; one clause in the notes saves a round.

## Question 4. Keep from S before it is deleted
- **The lane:** `mut-e/out/*.jsonl`, `progress.log`, `order.lst`, the final `unkilled.txt`, report 5. If it is not judged, also `mut-e/vpr`.
- **`orchestrator-state.md`** and a short `proof-commit10.txt` (session 5 kept both kinds). The proof's numbers otherwise stand only in the state log.
- **Part W's probes:** the 179 `.c` files of `S/il-analyst-W` (16 KB as `.tar.xz`). `t-w.md` cites `n2/` and `n3/`, and report 3 cites `r3/x`.
- **Audit E's programs:** `S/audit-e/p` (13 KB as `.tar.xz`). `audit-e.md` and counsel report 2 cite them by path.
- **The other role reports** (lint-owner 1 to 3, il-analyst-L and -V, edg-backend 1 to 3, test-mutator 1 and 2), and this one.

The kept copies of the audits, both earlier counsel reports, `t-f.md` and the partial Audit W equal their originals. `t-r.md` differs by its "Superseded" note, which is right.

**Cleanup:** remove the five worktrees under S (`base-wt`, `e1-wt`, `e2-wt`, `w-wt`, `w1-wt`) with `git worktree remove` before deleting S. Delete only `refs/tmp/s15-s6-*`; the two `refs/tmp/cxxlib-s3-*` are the live session's. That session is running, so not hosting the batch's check is right.

## Your proposal
Cutting 10L without the lane is inside the plan (§4: "runs after the audits, in the background"). "Then close" is not, until B1 is met. **The alternative,** holding 10L for the lane, gains nothing: the lane tests Commit 10's rows, not the lint.

## Checked, and not checked
Read: the plan §4 to §8, the state log, EL2 and EL3, the diffs, the suite logs, both drafts, the notes. I ran no build, verifier or lint.
Taken unverified: the Fable call count, the "Slips" and "passed their share" lines, the CI and old-computer passages, and that every `cm_*` fixture is used by a test.

## Needs
The results of A1 and A2, and report 5 or the decision to record it as owed. If A1 shows a problem or A2 verifies, call me again before the cut.

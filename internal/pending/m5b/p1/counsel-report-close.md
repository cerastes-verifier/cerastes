**Proceed after the changes: go to commit once 1 to 4 are done and the old computer's run is green.** No soundness stop. 4 questions answered, none sent back.

**Q1, the status entry**
1. **Blocking (untrue):** "Each commit's final source against Step 0's lists". Only Commits 1 to 3 have a proof (`proof-c1h`, `-c2b`, `-c3.txt`). For Commit 4 I found no regeneration, no proof and no full `run_selftests.py`, though it changes vlibc's headers and `scripts/vlibc_contracts.py`. What it had: `tests/vlibc` with compiler_knows (689 + 10), 190 contract tests, the driver self-test and static stages. Say so, and put both under "Not run, owed" (S15's comparison and the joint check cover them).
2. **Blocking (evidence):** the acceptance run started at 00:39Z on Commit 3's source with Commit 4's tests, not on `53dd9983f8`. Say that beside its result.
3. **Should fix:** deviation (10) says "up to 495k"; the log has edg-backend-K at 543k (22:34Z). The state log is not in `internal/pending/m5b/p1/` and `build/` is ignored: copy it, as s3 did.
- The rest agrees: 14 Opus and 2 Fable audits, three Fable calls, the seven that blocked, 1600 to 1617, and the removed `expect:` lines (all in files that 1029, 1039 or 1604 cover). No `inhale` or `assume` added in `src`.

**Q2, acceptance (§6):** met but for the joint check, the running end-to-end tests, and the old computer's cleanup (`LANE-OPEN`, `ZOMBIES-OPEN`). Row 11 as "built", done when the joint check is green, is right. Plan §3 also names `internal/notes/done.md`: no M5b line there; add it now or give it to whoever closes the row.

**Q3, the passages:** a reader can start from them, but the writer of the joined handoff could leave old text standing.
4. **Blocking (a few lines):** list what to remove or replace in `internal/handoff.md`: L1 and L6 (next: the pin move), L26 (old pins), L27 ("No session pins this tip"), L28 (vlibc waits), L37 (start the pin move), L41 (keep `vlibc-more`, `m5b-fork`), L42 (1600 to 1617 used; 2000 ff. and 2100 ff. given out), L46, L63, and in §5 the `mode(__QI__)` bullet with its "the pin move refuses them", and 744. L27, L28 and L63 contradict your §1. Also say that `m5b-keep-written` and `cxx-library` still stand at `5408be799f` and must fast-forward first.

**Q4, the cut:** nothing is lost; `m5b.md` line 3 names `git show 9ee8ac2ba2:...`, and the 25 upstream sections moved (I compared headings and the diff's start, not every line).
5. **Should fix:** pointers to text now gone: record 0001 L304 ("What the pin move changes"), 0017 L214 (T-U, F-A), `il-inventory.md` L10038 (T-U, F-A). Give them the `git show` form you used at 0001 L283. Record 0011 L477 still says "owed ... 17", but it is built (`encode.cpp` 53707, `pragma_system_diag_pragma.c`): say refused. `CLAUDE.md` L83 and 0001 L269 still find their heading.

**Checked:** the log, plan §3 and §6, the documents' diff, proofs, audit verdicts, commits, submodules, `refs/tmp` (the 11 left are other sessions'). **Unverified:** the disk, scratch and zombie numbers, and the old computer.
**Needs:** that run's last lines. `static.log` shows only the docs check: rerun the static stages on the final documents. No Claude trailer on the commit (`CLAUDE.md`).

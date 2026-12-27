# Counsel report 3, S15 session 1: the checkpoint before Commit 2, and the close

**Proceed after the changes** (findings 1 to 4 before Commit 2, finding 5 before the box check starts). 4 questions answered, 0 sent back. I found nothing unsound in the sources; Audit C2 had not reported at 20:56Z.

## Findings
1. **(blocking, evidence) Audit C2 is open.** `audit-c2/` has no `report.md` and no `URGENT.md`. It covers `pure` and quantifier applications, the byte-range body, and an inserted `unfold` beside frozen exits. Commit 2 waits for it. If it leads to a change in `src/`, then c1's proof, T-F and the affected tests run again on the new cut.
2. **(blocking, evidence) The Viper of the new programs has never been linted.** `proof-c1.md` skips the lint because no *existing* text changes, and `test-mutator-e-report-1.md` lists it under "Not run". lint-owner-c's 55,797 files are the base, S14's and the merge's. `build/vpr` holds no `const_conv_*`. Yet the lint got new refusals today (`383163a5db`: store order, one binding for a temporary), and these programs are the first with writes through casts. Regenerate every new and flipped file, both `const_find` examples included, through the hook (no Silicon) and lint them with the committed lint (`c1ec70e7`). Otherwise the first to see a problem is the box's "viper lint" stage, after all the tests.
3. **(blocking, record; cheap) Two records are changed and not amended.** Commit 2 lifts `owning` over a pointer to `const` for a global or `static` local (record 0054 item 5, line 295: "a pointer to a `const` or `volatile` type" is rejected) and for a field (record 0055 item 2, lines 84 to 86; the new text at `encode.cpp` about 51428 even cites it). Neither file has a note, and 0078's "Amends" list names neither. Add both, and 0025 item 4, which has its note but is missing from the list.
4. **(blocking, text; cheap) One sentence in 0078 "As built", Commit 1, is out of date:** "two of them are owed before Commit 2" was done by `383163a5db`. Then run `static-stages.sh` on the final tree: `static.log` (20:24Z) ends in a failure (`memory.html:4189`). The page was edited and `build/doc` rebuilt right after it, and the state log says green, but no green output is on disk, and the tree has changed since.
5. **(blocking for the check, not for Commit 2) `rec/viper_mutate.patch` is a script change that is still outside the tree.** It changes `scripts/viper_mutate.py` and `test_viper_mutate.py`, which `check.sh` runs in "harness self-test". Landed after the check starts, it breaks "once, after the last code change". It applies cleanly now (`git apply --check`). Commit it before `boxcheck.sh update`, with its suite run once.
6. (should fix) `test_run_tests.py` ran in two classes only (66 tests), though Commit 2 changes the harness. Run it whole before the box: a red there stops `check.sh` before its tests stage.
7. (should fix) The message says a write to a `const` object "fails its permission row wherever it stands". Two exceptions are pinned: a direct cast write into a `static const` array is *refused* (`const_conv_readonly_direct_write.c`), and a store in a branch that equates two distinct objects verifies (`const_conv_sums_dead_branch.c`). Say "is reported or refused, but in a branch no execution reaches".
8. (note) Audit C's S1 and N5 are closed: 13 files, 50 passed, 0 failed (`run3.log`, 20:51Z), after `run2.log` failed 4 `native-ok` runs of `const_conv_owns_range_offset.c`, which was then edited. Count from run3.
9. (note) Audit C's report and `t-f-c.md` are in `internal/pending/s15/s1/`. Still to copy: Audit C2's report, `counsel-report-3.md`, `lint-owner-c-report-1.md`, `test-mutator-e`'s reports.

## Questions
**Q1. No soundness content. Settled: the acceptance for Commit 2 is met but for findings 1 to 4.**
- *`expect:` lines:* I read the whole diff of `tests/`. 39 existing files change: 23 in place, 16 moved. Each outcome is the plan's or 1522's; no golden file changes. The moved programs equal their originals but for comments and the contracts 1522 (4) allows (`fnptr_cast`, `fnptr_return`).
- *Source:* `src/` and `include/` equal c1 but for the comment in `verify_main.cpp`. The diff adds no emitted `inhale` or `assume`.
- *`strchr` shape:* `const_conv_find_string.c`, with three must-fail callers (frozen, literal, read-only). *Positive and twin for each lifted refusal:* yes, since S1's files.
- *Message draft:* no Claude trailer, which is right: `CLAUDE.md` overrides the harness reminder.
- *Alternative:* commit now and let the box find the rest. That costs a second full check for a red lint.

**Q2. No soundness content. Settled: yes, shown.** The seven test files are unchanged since `25b1b3e113`. I compared their eight raw outputs, `merged/rej-out` against `proof-c1/rej-out`: 0 lines differ, text included. No report names these pins, so put that sentence into `proof-c1.md` or the status entry. It holds for c1; repeat it if `src/` changes.

**Q3. No soundness content. Settled: yes, a documents-only close is covered, under a test you can run.**
- *The test:* `git diff --name-only <checked commit> HEAD` lists only `internal/`, `plan.md` and `.claude/plans/`. Precedent: question 1414 (`joined`, documents only after the checked commit). `doc/`, `tests/` (its README too), `scripts/`, `src/` and `include/` are not documents here. If a page must change, run `build_docs.sh` and both `check_doc_examples.py` forms again and say so. Run `check_paths.py` after the close: it reads every tracked path. Do not rename a decision file: the lint looks records up by number.
- *The red rule needs three additions.* (a) A red tests stage skips all later stages, so "passes alone" is green only with `boxcheck.sh rest` green too. (b) Read `oom_kill` in `status`; a run killed for memory is treated like the time limit. (c) A fix in `src/`, `scripts/` or `tests/` ends the coverage: the check is then owed again, or runs again.
- *The mutation lane* may run meanwhile, with its own `--vpr-dir`. A survivor that needs a new test is not documents-only: list it with its reason for session 2, or accept (c).
- *Start:* `run` refuses 48 jobs before 21:00Z. Handoff §1 promises a start by 22:00 New York.
- *Alternative:* hold the close until the check ends. It gains nothing if the test above passes.

**Q4. No soundness content. Settled: the draft is good; add these for a cold reader.**
1. The checked commit's hash, its result, the times, any test that passed only alone, and "documents only since".
2. The owner's exact step: `main` (`eb69d67d`) is an ancestor of `s15`, so `git merge --ff-only s15`, then his push. It brings S14, both merges and S15's session 1 together.
3. For the pin move: `m5b` takes in the new `main` first, and its Step 0 baseline is that commit.
4. What is **not** built, in one line: static storage, other arrays, members, the string atom on a result (sessions 2 to 5); still refused: `volatile`, `_Atomic`, a change below the pointee, `strchr` itself (1510).
5. Missing deviations: Audit C2 (a round beyond the plan), the lint commit `383163a5db`, and `scripts/run_tests.py` with its test, which the plan's §1 says session 1 does not touch.
6. Audit C's N1, plainly: a self-contradicting contract without a body makes what follows verify, now over `const int *` too, as it did over `int *`.
7. The mutation lane's result or "running", the run_contracts line (g++ refuses `const_conv_fnptr_contract_mixed.c` at level 2), the cleanup per machine, and "1 session of 5 used".
The handoff's title, §1, §2 steps 1 and 4, and §3 still describe the state before the check. They are the close's main edit.

## Checked
Read: the plan (§1, §2, §4, §6 to §8), the state log, Audit C's report and C2's briefing, `proof-c1`, `t-f-c2`, the reports of test-mutator-e, edg-backend-f and -g, and lint-owner-c, `boxcheck.sh`, `check.sh`, record 0078 (item 3, "As built"), 1522 and 1523, the diffs of `doc/`, `internal/`, `scripts/` and `tests/`, and the hunks of `encode.cpp`.
Taken unverified: the auditors' probes, the 333 runs, the regeneration's 33,944 files, the lint's mutant counts, and that the box is ready.

## Needs
Audit C2's report; the lint's output over the new files' Viper; a green `static-stages.sh` on the final tree. If C2 finds nothing and both are clean, no further call is needed.

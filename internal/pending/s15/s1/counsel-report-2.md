# Counsel report 2, S15 session 1: the checkpoint before Commit 1

**Proceed after the changes** (findings 1 to 4; Audit LL and the lint runs are still open). 4 questions answered, 0 sent back. Nothing unsound found in the sources.

## Findings
1. **(blocking, evidence) The lint's results on disk are older than the lint.** `lint_viper.py` changed at 13:10 (the capped amount). `lintcmp.log` (12:49), `lintcmp2.log` (13:04), `lint-stfull.log` (12:46) and the mutant counts in `lint-owner-b-state.md` (12:44) were made before that. `cof-new.log` (13:09) shows 38 problems on `cof_*` files, the refusal that change is meant to lift. `lintcmp3` and the suites were still running when I read. None of the older runs counts for the commit.
2. **(blocking, text; cheap) The limit is described too broadly.** Record 0078 item 2 ("A listed limit"), `memory.adoc` ("`const` objects", the parenthesis) and question 1523 say that a write through `c` under `reads(*c)` beside an address-taken `const` local is `permission`. Audit L3's `r4.c` has exactly that and verifies in l4: `c` is not assigned in the loop. Add the condition "and assigns `c` in the loop" in all three places. The page now tells users that a correct, accepted loop is refused.
3. **(blocking, text; cheap) "Programs that verified before and do not now" (0078, "As built") leaves out one class.** A `goto` or a `case` past the declaration of a `const` array also verified at the base (`test-mutator-report-1.md` §2: four programs, [R]). Approved (plan item 2; 1520), but the list must have it, and so must the status entry.
4. **(blocking, record) Two cited files do not exist in the tree:** `internal/pending/s15/s1/auditor-report-3.md` (question 1523) and `il-analyst-p-report-1.md` (record item 2). Only `advisor-report-1.md` is there. Copy them into the commit. Replace "LL: the lint." in "As built" with LL's outcome.
5. (should fix) 1523 says of the ways out "both tested". For the guarded program (F1, `r5.c`) only `owns(*c)` was run. The comment of `const_obj_limit_loop_reads_write_guard.c` says both are in the twin; `const_obj_local_loop_owns_write.c` has the guarded loop with `owns` only. Add that function (`c == &x || c == &y` with the `if`), or correct both sentences.
6. (should fix) The message names the jumps but no other newly refused program. Add: "Also refused now: a loop invariant `cerastes_owns(*c)` where `c` points at a `const` local, and the loop of question 1523."
7. (should fix) `docs.log` (13:10) stops at antora's first line and `memory.adoc` changed at 13:21. I found no result of `static-stages.sh`. Both are owed on the final text.
8. (note) `const_objects_error.c` is in no page, the only such file in `examples/memory/`. It is tested. Include it or say it is only the twin.
9. (note) Deviations to list: edits outside §1's S15 column (`written_amounts`, `resolve_written`, `switch_stmt`, `block_call_rows`, `owner_alias_rows`, `copy_struct`, and `encode_body` by agreement); none is in `loop()` or another function of S14's column that I could see. The end-to-end line "one `exhale` per frozen local" no longer holds for arrays.

## Questions
**Q1. No soundness content. Settled: the acceptance is covered but for Audit LL, the lint over the final cut, and the static and docs stages.**
- *Planning's program, both modes:* `const_obj_local_array_loop.c` is `spikes/cl.c` with a header and one more `check`; it passed.
- *320 of 320 holds for this commit:* `src/` last changed at 12:51:48, the binary is of 12:52:03, the run ended at 12:58, and the tree's `src/` equals l4's (`diff -rq`). The only test files changed since are the three pin files: 14 of 14 on frozen l4 (`test-mutator-d-pins.md`).
- *`unfreeze.py`, T-L, rejections:* as `proof-l4.md` says. The times are l3's, but l3 and l4 give T-L's programs the same Viper.
- *`expect:` lines:* the diff removes 8, all in the seven approved files. The six moved programs are unchanged but for `param`'s contract, which 1521 (a) allows.
- *`run_contracts.py`:* nothing to run, no `const_obj_*` file has a `main`. *Trusted rows:* no emitted `inhale` or `assume` in the `src/` diff.
- *Alternative:* commit on the older lint runs; then the one guard against a freeze of too few elements is unproved for the text that lands.

**Q2. Fails closed. Settled: agree, it does not wait for the owner.**
- *Why:* `.claude/agents/orchestrator.md` ("Audit rounds") and `plan.md` 492 pin a fail-closed finding "still open after three rounds **on the item**", and it "does not block the commit". B1, R1 and F1/F2 are one class on one item. The plan's stop is for an *existing* program newly refused; the differential shows none.
- *Why the advisor's Q1 is another case:* there a sound way to keep the programs was at hand (option B), so refusing was a choice of scope. Here F2 follows from item 1, which the owner approved: no amount repairs it (Audit L3, `r2_held.vpr`).
- *Say it as it is:* F1 is new in l4, made by R1's repair (l3 verified `r5.c`), and F2 was first seen in round three. 1523 should say "the third finding of one class in three rounds; one of the two comes from the last repair". Name 1523 in the session's text at the commit, not only at the close; no timer.
- *Alternative:* ask first. It costs a wait, and the recommended answer would be the same.

**Q3. Settled: your list, with these made exact.** All on the lint file that lands:
1. Audit LL: no wrong Viper accepted that record item 13 or `s9.md` does not admit; a new admission goes into `s9.md` in this commit. If LL changes the lint, items 2 to 4 run again.
2. The corpus as the base lint (`lintcmp3`); clean: l4's self-test files (5457 cases, the `cof_*` with capped amounts first), the 194 regenerated files, and the pins' 6.
3. No surviving mutant, with a class for the capped amount: cap dropped, cap at another amount, cap in a method without a freeze of that field.
4. Both suites pass. `PartESarrGlobalTests` fails in one order on the base lint too: run it through `run_selftests.py`'s own order; if red there, show the base red in the same order and list it. Do not count it as passed.
5. `static-stages.sh` green after the last text edit (it has the format, header, docs and example checks).
6. The cut: its `src/` equals l4's, its lint equals the audited one; the new files are in (`selftest_cases105.inc`, `scripts/testdata/freezes/`, the three pin files); the six removals are in this commit; no Claude trailer (`CLAUDE.md` overrides the harness reminder).

**Q4. No soundness content. Settled: the order is right.** S14 is closed, `s14` holds `main` (`eb69d67d`), S14's handoff expects this merge, and §1 only asks that Part C starts after Commit 1. Briefing 7 is good. Add:
- **The lint suites whole on the merged lint before Commit 2,** not only "the two new class families" (its point (e)): the merge changes the lint, and plan §7 asks for both suites before such a commit.
- **An interplay program for Commit E:** a function whose contract hands a node over by its block, with a frozen scalar and array in scope at the `return`. The four listed all concern walks.
- **S14's new programs that have a frozen local** are new to T-L: list them and run their verdicts, not only the text proof.
- **Part C's baseline is the merge commit's regeneration,** not Commit 1's. T-F was measured on l3's base (`partc-wt`): 1522 and the plan's flips hold only if the merged build gives the same outcomes; any other is a question again.
- **Audit C's briefing** says "the diff to Commit 1" and "the lint did not change": change both, and give it the interplay programs.
- *Alternative:* Part C first, then the merge. Audit C would read code that is not what lands in `main`.

## Checked
Read: the plan; the state log; the three audit reports; `proof-l1`, `-l3`, `-l4`; the test, lint, spike and encoder reports named above; the diffs of `internal/`, `doc/` and `tests/`; the hunks of `src/` by function, not line by line; `r2`, `r4`, `r5` with their results; the three pin files; briefing 7 and Audit C's.
Taken unverified: the auditors' and agents' runs; that briefing 7's three code conflicts are "both add".
I ran `git merge-tree --write-tree` twice to see the conflicts: it left unreferenced objects in the shared object store, no ref and no file. One scratch script is deleted.

## Needs
Audit LL's report; `lintcmp3.log`, the shard logs and the mutant counts on the 13:10 lint; the output of `static-stages.sh`. If they are as Q3 says, no second call is needed.

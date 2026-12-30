# counsel, call 4: checkpoint before Commit 1L and before the close, M4.8 session 1

**Proceed after the changes** (1L: B1 and B2 before the commit, S1 recommended with it; the close: S2 to S7). Six questions: six answered, none sent back. No wrong program that verifies was found. I did not write a file: please save this text to `build/m4.8/s1/counsel-report-4.md`.

## Findings: Commit 1L
**B1 (blocking until done). The whole lint has no green run on the final text over the part's Viper.** `S/lint1L/steps.txt` has `newvpr rc=1` (04:50Z, 364 problems, the `keeps` files, with the lint from before Audit L's fixes). `changed` is from then too. lint-owner-2 ran only the *rank rule* over the 26,148 and the 204 files; the whole lint ran over a handful of probes and the 8 files of the new tests. Rerun on the committed text: `newvpr` without the four `keeps` files, `changed`, and those 8 files, all rc=0 (plan §7).
**B2 (blocking until green).** The two suites on the final text: 154 of 341 classes done at my last read, none failed. The sha256 of `lint_viper.py` equals `src.sha`. Also `run_tests.py --check-headers` and `format.sh --check` on the cut tree: four tests come, two go, one comment changes.

**S1 (should fix, best in 1L). A row stays in force after a name in its GUARD is assigned.** `_lint_order_method` stores only the names of A and B (`scopes[-1].append((*row, _order_names(row[0]) | _order_names(row[1])))`), and an assignment drops a row only by those names.
- So in `r = c && a < b; c = 1; r = c && a < b;` with the second row dropped, the first row (guard `v_c__2 != 0`, the old `c`) still counts for the second use. This is S2 of Audit L again, by another way. Found by reading; I ran nothing.
- Not blocking: it needs an emission defect, `unorder.py` refuses the text, and the base's lint has no rule here.
- Fix: add the names of the guards, `| {x for g, _ in row[2] for x in _order_names(g)}`, with that text as a refused case. The change can only refuse more. Then the rule again over the 26,148 files, and the suites again. If you do not take it, state it in 0088 "The lint" and `s9.md`: the record now says "each ordering in code has its row under the same guard, with its sign".
- Note for the same place: an assignment to the heap (`loc(..).f := ..`) drops no row either. The rows I saw hold loaded values in temporaries, so I name no case.

## Findings: the close
**S2. The draft leaves out the cost of `--exhaleMode=2`.** Two pinned tests (`heap_loop_replace_false_alarm.c`, `heap_loop_swap_false_alarm.c`) gain one wrong `invalid-free` row each. The harness compares multisets, so adopting the flag changes two `expect:` headers: his word is needed for that too. It is in `lane-f-stage1.md` and `m4.8-s2.md`, not in the draft.
**S3. "The one to look at is 2340" says nothing to a cold reader, and 2345 belongs beside it.** Write both out:
- 2340 has soundness content: programs that compare pairs which the letter of ISO C leaves undefined verify, as the approved plan says.
- 2345: his answer 2201 (a) rested on "every program that verifies today still does", and two forms no longer do.
**S4. "Five tests more" is wrong:** the tree has four new files (two pairs).
**S5. C1, C2 and F6 are not in `m8.md`** (its section "From M4.8 session 1" has no entry; the log has them as owed). Stage 1 shows that neither flag helps them, so they go there now, whatever stage 2 says. `m4.8-s2.md` §2 ("Without the flag C1, C2 and F6 go to `m8.md`") should say so.
**S6. Say what Part N does not cover:** E8 and E14's first form still end with status 3 (0088 item 2e). For `@@MUTANTS@@`: the lane stood at 60 of 69 tests, all rc=0, and starts no new test after 06:04Z. Name the tests it does not reach.
**S7. The handoff is still the planning's** (l. 45: "State: not started"). It needs the M4.8 passage, the owed full check with 1L's hash, and the container.
**N1.** `AGENTS.md` and `.codex/` stay out: add files by name. No commit of the session has a Claude trailer; keep it so, by `CLAUDE.md`, whatever a harness reminder says.
**N2.** `lane-m/run.py` is only in `build/` and on the lane: copy it to `internal/pending/m4.8/tools/` before the cleanup.

## Questions
**1. The exception on the left of `==>`, and another audit.** *No soundness content for the tool; the exception gives up a little evidence.* **Settled: right, and no further audit.**
- The contract's meaning S is *required* there. The right side of `S || X` is evaluated where S is false. S implies C's order, so `!(C) ==> row` would skip the states where C's order holds and S does not.
- A slip the other way, `!(S)` for `!(C)`, asserts the row in more states: fail closed. What the exception really gives up is S under two negations in a path (`!(!(S)) ==> row`). One node has one meaning (1d), so the same slip shows in the statement's own line, which is read.
- Optional: refuse S there under an even number of `!`. I found no right text with that shape.
- I read the whole diff of `lint_viper.py` and `lint_mutate.py`. The fixes do what Audit L asked, and S1 above is the one gap. The one loosening (an order in an index or a permission of a body's line) still needs its row. *Alternative:* a third round, for rules that change no output of the tool; not worth it.

**2. The `keeps` pair held out.** *Fails closed (a false alarm of the lint).* **Settled: enough, stated as it is.** The held files equal the committed ones byte for byte, and the two meanings agree on every accepted form found, so the pair never told them apart. `pred_walk_reject_keeps_ordering.c` stays in `tests/` and pins the refused form. Two corrections: I found no case that names `keeps` in `src/viper/selftest_cases125.inc`, so name the self-test case you mean or do not lean on it; and say in the status that this sentence of 1c has no running pair until S9. *Alternative:* keep the pair in `tests/`: the Viper lint is red.

**3. Stage 2 or the mutation run first.** *No soundness content.* **Settled: phase 1 of the mutation run, then stage 2, then phase 2.** Phase 1 (95,825 mutants, the classes whose kills cover a row) is running and was projected to end about the close of the night 30/31 December. Phase 2's kills cover nothing, so it can wait. Stage 2 comes before it because its result needs the owner's word, and a flag must be in before the one full check. The runner goes from phase 1 to 2 by itself: stop the container (or set its `jobs` file) for stage 2, and never run the two together, since a time-out under load is "not measured". Tell the owner that the mutation results are for today's options. *Alternative:* stage 2 tonight: it delays the reading that session 2 exists for.

**4. The container that stays.** *No soundness content.* **Settled: inside the rule** (`orchestrator.md`, "Cleanup on every machine"; handoff §4, "Containers"), if the *handoff itself* names it, not only `m4.8-s2.md`: host, name, lane folder, reason, stop and resume commands, who removes it (session 2), and that it does not restart after a reboot. At the close check `docker inspect -f '{{.HostConfig.Init}}'` and count the zombies.

**5. The status draft.** S2 to S6. I checked these against logs or git and they hold: 366, 76 and 292+1 tests; 24 of 26 ports; CH2O's line; 73 test files in Commit A; the two `expect:` changes since `6a648313a2` (no other `expect:` line removed); 19,893 = 19,841 + 52; the sweeps (15 same, 4 refused, 1 not linked at level 2); lane F's times.

**6. Session 2.** *No soundness content.* **Settled: a session of its own.** The plan foresees it (§6, "Split points"), the row is sized 3 (4), and the last session opens only when S19 to S21 are closed. Start it when phase 1 has ended. Your list, plus:
- the plan's "Read with the run" entries (1116, the `break` exit, the null tests, the lost read chain, `offset_of == 0`, record 0038's four lines, the fifteen programs);
- `base_differs.txt`, `failed_tests.txt` and the 12 tests without a mutant, read by hand;
- what the Part P and N mutation lane did not reach; `mutate.py --list` over `tests/memory`; the decision on `tests/long`.

F18 must not hold it: if S20 is still open, F18 goes to the last session, with 2343's off-by-one class. A flag that the owner adopts is a tool commit, and lands before the full check. *Alternative:* fold it into the last session: new twins and the owner's answer would then come while the joined tree waits.

## Checked
- In the sources: the lint diff, Audit L, both lint reports, 0088 "As built", the plan's §2 and §6 to §8, the state log's tail and part of its middle, the held pair, the four new tests, the commits' messages.
- From reports, not re-run: every Silicon outcome; that the two new pairs pass in both modes on p1 (test-mutator-H-4's state file only; I found no run log); the lane's state on clang4.

## Needs
1. `S/lint1L/suites/rc.txt`: 341 classes, all rc=0, on the committed text.
2. B1's three lint runs, and the header and format checks on the cut tree.
3. The run log of the two new pairs, or one run of them on Commit 1's build.

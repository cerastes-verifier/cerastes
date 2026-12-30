# counsel, S19 session 1, report 1: checkpoint before Commit 1 (Part A)

**Proceed after the changes.** Three findings block (1 to 3). None is a soundness hole and none touches `src/`: the audited, proved text of `a1` can land as it is. Of the four questions, 1, 2 and 4 are answered; 3 goes back to you for the owner.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s1.

## Findings
1. **Blocking: the page's number for eight `static` locals is false.** `S/lane-runs/o-c3/table.tsv` has ended: `c3_static8.c` on `a1` is **exit 3 in both modes after 47 s**, "Silicon did not produce a verdict (exit status 1)", peak 7.1 and 6.3 GB. That is not "eight a minute or more" (`memory.adoc` 2187-2188).
   - It fails closed, and the base gave no verdict in 300 s either.
   - Plan entry **C3 is therefore cured for four locals, not for eight in this shape**. `c3_calls4.c` (eight handed-out locals, four calls) verified in 16 s, but on the older binary `il-c2`.
   - The log does not say why Silicon stopped (heap, stack or other). Say so in record 0086 item 5 and in "Not built", keep C3 open in the state log, and do not write "C3 fixed" in the commit message. Part C or D owes the cause: Silicon's own output on the kept `.vpr`.
2. **Blocking: the kept inverse tool is the old one.** `internal/pending/s19/tools/unname.py` (535 lines) is not the `S/tools/unname.py` (556 lines) that the proof used. It lacks `less_shares`, the first-cap form of question 2230, so by its own rule it refuses the 66 files with that line. The record names this path and the join applies this tool. Copy the current one. Add `between.py`: the record's item 1 rests on it and it is not kept.
3. **Blocking for the commit, not for other work: the capped run.** It is the only evidence that no cap refuses a program that verified (a plan stop; record 0086, "Existing Viper that changes"; the proof compares text only). Known now: 20 of 20 in the sample and 119 of the other 773, all exit 0.
   - Commit when all 793 are exit 0, or when each other line has a base run showing the same outcome. "Not measured" is not an outcome.
   - The base times of the 20 slowest may follow the commit.
   - Waiting costs little: Part B is already on `a1` in `b1-wt`. edg-backend-3 forecasts 07:00Z to 09:15Z.
4. **Should fix, before the commit: `run_tests.py` has not run the 31 new tests.** Plan §7 asks for it, once each, both modes. test-mutator-3 ran `cerastes verify` with its own comparison plus `--check-headers`. The outcomes are good evidence, but the harness's own reading is untested, and otherwise first tested by the batch's full check. Append the 31 files to the lane the way `c4_cmds.py` does it. From its table, about 10 s a mode.
5. **Should fix: reproducers of the open exit 3 shapes are only under `build/`,** which git ignores. Copy `audit-a/q/{o3c_two_results_return_r,o4_member_results_r,q1_unseq_results_r}.c`, `audit-a/p/{c10_results_w4,a11_unseq_range_r}.c` and `t0/c3_static8.c` to `internal/pending/s19/s1/probes/`.
6. **Should fix: log as owed** `viper_mutate.py` over the 19 twins (plan §7, after the audits). test-mutator-3 expects cap and amount rows to survive, because no twin fails at one; each survivor needs its reason.
7. **Note: edits outside S19's column.** `CallItem::lends` and one line in `emit_full` (deviation 5) are in no row's column. I found no message about them in the state log. Name them to the sister rows and for the join.
8. **Note: the commit.** Stage by path; leave out `AGENTS.md`, `.codex/`, `scripts/` and `scripts/testdata/amounts/` (Commit 1L). No Claude trailer or session line, whatever the harness suggests (CLAUDE.md, handoff §4). Until 1L the committed lint refuses the new text, as planned.

## Questions
**1. Is anything missing or unproved?** Fails closed. **Settled:** findings 1 to 6 are the list. The rest of Part A's pre-commit items are there:
- the five items, with a must-verify and a must-fail test each; every twin fails at its line and category in both modes;
- Audit A: pass, nothing blocking;
- the whole-tree proof: 15,106 identical, 4,787 restored, 0 failed; refusals byte-identical;
- plan entries C5, C10, E19, E20, E3 and F14 verify, with their wrong twins failing, in both modes (`il-C2-ta1`, `-ta2`). That was on `il-c2`, before questions 2230 and 2231; the new tests cover the same shapes on `a1`.

**2. Audit A's notes 4 to 6.** No soundness content today. **Settled: (a)**, commit the audited text and make the changes with Commit 2, on these conditions:
- *Note 4:* add the caps' variables to `read`, inside your column.
- *Note 5:* the reset beside `fn_ = Fn {}` (lower.cpp 41175, 43317, 43866) is in `function`, `pure_function` and `wf_method`, where **S15's row holds a line** (plan §2's table). An edit there is a stop until that session is told. Otherwise leave the code and write a comment at `lend_state`.
- *Note 6:* `site_key` (13554) is outside your column and has many callers. Put the guard at item 5's `continue` in the sum row instead: skip the term only where both sites have an empty `via` or a derived key.
- *Proof:* Part B changes no existing file (Q2's report), so Commit 2's regeneration must equal **`a1`'s Viper byte for byte**. Compare with `S/a1/vpr` directly: `unname.py` against the base would hide a call that went back to the old text.
- *Audit:* give Audit Q these lines by name; Audit A did not read them.

*The alternative, (b):* a second whole-tree proof and re-read for changes with no verdict, and the capped run would no longer be on the committed build.

**3. Question 2233.** Fails closed (exit 3 before and after). **The owner's; and yes, the plan asks for more:**
- Plan §2's stops say a form outside the row's scope is "refused and pinned at once (M8), and listed". Exit 3 is no refusal, and the harness cannot pin it (`tests/README.md` 311: always a failing test). A refusal by name would be a new rule, so not yours or mine.
- M8 is doubtful as its home. The triage's rule gives M4.8 "an internal error on a program that looks correct" (`m4.8-triage.md` 20), the plan names that rule as S19's consumer, and entry E20 reads "two results of a declared-only function, then a lend of one: exit 3" (l. 273). Your 2233 text calls it only "outside the plan's list of forms"; tell the owner this too.
- Ask at **this session's** close, not the row's, so that option (b) can still go into Part C. Put Audit A's other correct shapes in the same question: `g = h;`, results in members or elements, several keeping calls in one expression.
- *Default without an answer:* (a), not built, with the reproducers kept (finding 5), an entry in `m8.md` "From S19", and one line on `memory.adoc` that such a correct program can end in "cerastes bug" (exit 3). The page says nothing of it now.

*The alternative, (b), capping the output amount in Part C:* a rule change with its own audit and proof.

**4. The page's numbers.** No soundness content. **Settled:**
- *Ten calls, "about 20 seconds":* measured, 17 to 20 s (`tm3-a1`). Keep.
- *The whole structure:* no number is left. Eight members take 15 and 16 s. Keep.
- *Four `static` locals, "about 15 seconds":* measured, 14 s. But "four of each" is unclear: the test has four locals in four callbacks and more than ten calls.
- *Eight:* false (finding 1). T-0 gave no basis for it either: both its rows are the base, without a verdict.

Text the measurements support: "... speaks of every one of them (<<...>>): a file with four such locals, each in a callback of its own, takes about 15 seconds, and one with eight may end without a verdict (exit status 3). Move them to file scope."

## Checked
In the sources: `src/` and `include/` equal `a1`; no `expect:` line of an existing test changes, and no golden file; the `lower.cpp` diff adds no `inhale`, `assume` or axiom; the 31 tests in the tree are the drafts that ran; the lane tables, proof logs and refusal files named above; record 0086 against the version in `a1`; Part A's emitted `call_lend_struct_eight` is 99 KB (acceptance: under 100 KB).
Taken from the brief or the state log: the `format.sh`, `build_docs`, doc-example and `run_contracts` results (I found no log of them in S), the owner's answers to 2222 and 2227, and Audit A's own probe runs. I did not re-audit the code.

## Needs
- `S/c4-report-1.txt` when the run ends (finding 3). If every line is exit 0 and findings 1, 2 and 4 are done, commit without calling me again. Any other line: send it to me with its base run.
- Silicon's raw output for `c3_static8.c` on `a1`, for C3's cause. It does not hold the commit.

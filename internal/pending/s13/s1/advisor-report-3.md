# Advisor report 3 (S13 session 1, before the close; Opus, 2026-12-24; read only, no verifier run)

**Verdict: proceed after the changes. Five questions settled; 1208 and 1210 are the owner's (review, nothing blocks).** No finding touches soundness or the commit under check (3cc26a41). All changes are in the close's documents. Findings 1 to 3 must be in before the close-out commit.

## Questions

**Q1. Fails closed. Settled: §7 is met by what is on disk, but for the full check, the cleanup and the close-out commit.** I agree, with these claims to correct:
- *Status, "The proofs", is too strong.* `f2/unnest.log` ends "NOT item 17: 6": three examples whose source lost its written fold. Write: "...gives the old text byte for byte, position maps too, for every changed file but the six of three examples whose source lost its written fold (`owning_list.c`, `lists_owning_second.c`, `trees_folders.c`; these verify)".
- *Status, "What blocked, all fail closed", is wrong for FL.* The lint accepted a dropped list unit, and Silicon then verified the altered text (`auditor-report-1.md`, FL-1). Write: "What blocked (no verdict of cerastes was wrong): ... FL, a hole in the lint, our second line: it let an altered text pass that the encoder does not write; closed before Commit 1; ..."
- *Record, "As built", "every listed limit is pinned as it behaves":* add "but the `return` half of 1208 (exit 3, which a test cannot expect) and the caps for three and more links (the self-test pins their text only)".
- *End to end (19:03Z)* is "in the transcript" only. Put the outputs in `internal/pending/s13/s1/`. I confirmed one part: `own_list_stack.c`'s Viper equals the base's in both modes.

**Q2. No soundness content. Settled: add these to the status entry.**
- "The auditors' own programs ran in C23; only a few ran in C++20 too. Our tests ran in both."
- "Commit 3's stricter lint rule was not read again by an auditor." (I read the diff: it only refuses more.)
- "Slow, fails closed: nodes with three or four links to their own type, and some functions over trees with several links open, gave no result in 300 s on a loaded machine; the three-link one gave none before S13 either (`m8.md`)." `m8.md`'s "Slow" lacks Audit U's U-5; add it.
- "Three auditors", not two: FL, U and re-read 1 each say so.
- The must-fail times under load are upper bounds (longest 76 s, limit 120): one clause is enough. The narrowed mutation run is stated well.
- For the Fable read (`m4.8.md`), add what no audit reached: the caps of 8 and 4 with chain prefixes, `goto` out of a loop, a `CERASTES_CHECK(0)` behind a loop's entry with a nested fold (Audit F, "Not reached" and 6).

**Q3. Fails closed. The owner's, both; the defaults that stand until he answers are right. 1210 can be answered cold. 1208 cannot: its facts are wrong.**
- *More than two programs change.* I ran the auditor's `whichroot.py` over `v3/vpr` and `v3/st`. Root folds at depth 1 with a payload and a site stand in **eight** tests (the two `fnptr_node_payload*`, six of S13's) and **four** self-test cases.
- *Two of them pin today's outcome:* `own_deep_limit_root_payload_site.c` (`expect: error lifetime @ L40`, would become `permission`) and `s13f_root_payload_site_one_level_has_no_row`. So (a) also asks for an `expect:` line, which only he can give.
- *"By the auditor's reading (not run)" has no source:* Audit F says nothing of those verdicts. That they stay is my reading (report 2, Q2).
- *Not "the next session that edits lower.cpp":* that is M4.7's session 7 or 8, whose list of flips he approved without this. Name **S14**, which calls `fold_node` at depth 1 (`s14.md`).
- Replace the last sentence of the facts and option (a) by:
  > With one node open the same check would change the Viper of eight tests (two older than S13: `fnptr_node_payload.c`, `fnptr_node_payload_untested.c`) and of four self-test cases. The verdicts should stay (by reading, not run) but for two pins of today's outcome: `own_deep_limit_root_payload_site.c` goes from `lifetime` to `permission`, and one self-test case that expects no such check is turned round.
  > **(a) Yes, in S14 (recommended),** which works on the same function: one condition dropped, a new test for the `return`, the two pins changed by your word, a regeneration that may change these programs only.
- `m8.md`'s line on 1208 has the same count of two.
- *Status against §8:* the entry lists 1208 and 1210 under "Settled without you", but §8 asks them. Write under "What you need to do": "Two questions are open in the handoff's §8, 1208 and 1210; each has a default". End both entries in `questions.md` with "Open for the owner's word: `internal/handoff.md` §8".

**Q4. Fails closed. Settled: right.** The lemma keeps the base's Viper, method by method (`auditor-report-5.md`, 3), and the pair verifies / fails with `check` L22. The alternative (open it) refuses lemmas accepted today. Log it as "settled by the orchestrator, confirmed by the advisor".
- *Note:* `memory.adoc` 3071 to 3073 lists "the same in a lemma" under "Reported although correct", but a lemma that holds `cerastes_reads(*s->head)` is accepted. Mend it with the next page change, or now with the docs stage run again.

**Q5. No soundness content if the tree is unchanged. Settled: yes, in three cases.** `check.sh` stops at a red stage, and several earlier sessions ran the rest by script (`status.md` 158, 193, 242, 418).
- *(i) A lost run* (Silicon's 300 s, memory, `NothingLeftBehindTests`), no file changed: same lane, same build, before `fullcheck.sh clean`. Run the later stages first and the lost test alone last: any harness run empties `build/vpr` (`process.md` 379). The Viper lint must count about 15,751 files (v3's 15,743 and the four twins in two modes [inferred]). If the self-tests stage falls, everything from "tests" on is owed.
- *(ii) A mend in tests, `doc/` or the lint only:* the mended file's own stage and every stage that reads it, then the skipped ones. For the lint: its suites, both lint runs, the token table.
- *(iii) A mend in `src/`, `include/`, or the harness:* the whole check again. The plan says "after the last code change", and the green stages would speak of another program.
- A test with another verdict than its `expect:` line is no lost run: stop and find the cause.
- Tell M4.7 before a second run; it waits for the box. Your recommendation lacked (iii).

## Findings outside the questions
1. **Should fix, before the commit: the handoff asks 828, which the owner has answered.** `m4.7:internal/questions.md` 4154: "The owner: (a)", built in `5e4801d9ee`. Drop it from §8 and from §2 step 2: "828 is answered (a) and built on `m4.7`". §5 (line 167) calls 824 and 828 open too: add "closed on `m4.7`, not in this tree".
2. **Should fix: §2 step 3, "Start session 7":** it is running. Say so, or he starts a second one in the same worktree.
3. **Should fix: line 6, "This file is written on the branch `m4.7`":** this version is written on `s13`.
4. **Note:** the floors 5282 and 1642 match `m4.7`'s tip now (5247, 1634), but that session still commits. Keep the rule first and add "read both files at the merge".

## Checked
The state log; plan §1 to §8; record 0073 "Amended by S13" and "As built"; questions 1208 to 1212; the drafts; the five audits; both lane reports; test-mutator-b 1 to 4; lint-owner-b 1 and 2; Commit 3's lint diff.
By my own commands: the removed `expect:` lines are the approved ten (the doc example's file replaced); the nine moved or flipped tests keep their program but for the `// <- here` comment; no `inhale`, `assume` or axiom added in `src/`; no Claude trailer; `src/` and `include/` are the same in v3 and 3cc26a41, so v3's proofs hold for the checked commit; the merge of `main` is documents only; v3's lint and token logs are clean.
**Unverified:** all times; the counts of the harness runs (from the reports); the third `cd`; that every older "Not built" form has its pin (I saw those of `own_via_*` and `own_deep_limit_*`).

## Needs
The full check's result with its lint file count, and the cleanup per machine, for the two @@ lines. No further advisor call if the check is green or falls under Q5 (i).

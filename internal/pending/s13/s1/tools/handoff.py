#!/usr/bin/env python3
"""The handoff's S13 parts at the close (M4.7's parts stay as main has them: its session 7 rewrites them on its own branch).  argv: the tree, a text file with CHECK= and MACHINES= lines."""
import pathlib, sys
W = pathlib.Path(sys.argv[1]); v = dict(l.split("=", 1) for l in pathlib.Path(sys.argv[2]).read_text().splitlines() if "=" in l)
p = W/"internal/handoff.md"; s = p.read_text()
def once(o, n):
    global s
    assert s.count(o) == 1, (o[:90], s.count(o)); s = s.replace(o, n)
once("# Handoff after M4.7 session 6 (2026-12-24, UTC): the full check runs in parallel;", "# Handoff after M4.7 session 6 and S13 (2026-12-24, UTC): S13 is built, its full check is owed as the joint one with M4.7 and S17 (cerastes closes every node a function opened and opens a node reached through links), on the branch `s13`; M4.7: the full check runs in parallel;")
once("**S13 is planned (2026-12-24) and runs beside M4.7's sessions 7 and 8,** in the worktree `.claude/worktrees/s13`: §2 step 3, §3 \"S13\". **S17 is planned too** (2026-12-24)",
     "**S13 is built (2026-12-24, one session); its full check is owed,** on the branch `s13` (worktree `.claude/worktrees/s13`), which holds `main` as of `0becf236`: §1 \"S13\", §2 step 3, §8. **The parts of this file on M4.7 are as its session 6 left them;** its session 7 ran the same day and rewrites them on `m4.7`. **S17 is planned** (2026-12-24)")
once("- **Machines.** M4.7 keeps", f"""- **S13** (branch `s13`): Commit R `6d1f43fe` (record 0073 items 17 and 18), Commit 1 `ef2ed867` (the fold on demand closes every open node), Commit 2 `ef4b2dab` (a node reached through links is opened), Commit 3 `3cc26a41` (record "As built", four tests, one lint rule), then documents and the merge of `main`. **The full check:** {v['CHECK']}
  What a user gets: rotations, a swap of two nodes, `n->next->value = 3`, `s->head->value`, `free(t->left)`, `switch (n->value)` with nothing written but the contracts. What it leaves: `m8.md` and `m4.8.md`, "From S13 session 1". Reports, probes and tools: `internal/pending/s13/s1/` (`tools/unnest.py`: the inverse transform; `tools/fullcheck.sh`: a full check on clang4 by one command; `tools/oldpc.sh`: a test run on the old computer).
  {v['MACHINES']}
- **Machines.** M4.7 keeps""")
i = s.index("   **Start S13** beside it when you like:"); j = s.index("   **Start S17** when you like:")
s = s[:i] + """   **`s13` reaches `main` with the joined branch** that M4.7's session merges from `m4.7`, `s13` and `s17` and checks once for all three (your decision of 2026-12-24): bring that branch in when its check is green, not `s13` by itself. For who merges: both sides change `src/vir/lower.cpp`, `vir.cpp`, `check.cpp`, `src/backend/encode.cpp`, `scripts/lint_viper.py`, `src/viper/selftest.cpp` (its case files: S13's is `selftest_cases100.inc`, M4.7's are 95 to 97) and the two
   floors in `scripts/check.sh`: `VIR_CASES_MIN` is 5200 plus both sides' additions (S13: 35), `VIR_REJECTIONS_MIN` 1597 plus both (S13: 8); M4.7's session 7 named 5247 and 1634 for its side, which would make 5282 and 1642.
""" + s[j:]
i = s.index("**S13 Deeper automatic folds** (`.claude/plans/s13-deeper-folds.md`; branch `s13`; no build there yet)"); j = s.index("**S17 Contracts that also run** (`.claude/plans/s17-contracts-that-also-run.md`")
s = s[:i] + """**S13: one Fable read of its whole diff is owed before M4.8** (your 1202), on or after December 28, 03:00 New York time, by whichever session then runs: `git diff 76b9c7b7..3cc26a41 -- src scripts include`; where to look first: `internal/notes/m4.8.md`, "From S13 session 1". Its audits so far were Opus's.

""" + s[j:]
once("M4.7's sessions 7 and 8** (`.claude/plans/m4-7-sessions-6-to-8.md`, §4), M5b's pin move, S13, S14,", "M4.7's sessions 7 and 8** (`.claude/plans/m4-7-sessions-6-to-8.md`, §4), M5b's pin move, S14,")
once("7. **Question numbers:** M4.7 used up to 827; M5b has 1037 to 1049 left, S12 1119 to 1149.", "7. **Question numbers:** M4.7 used up to 827 in session 6; M5b has 1037 to 1049 left, S12 1119 to 1149, S13 1213 to 1249.")
once("## 6. Process notes\n", """- **What S13 leaves** (fail closed; `m8.md`): the two open questions of §8 (1208, 1210); an open deeper node's pointer after a call took the list and gave it back (`permission` at a read, a `lifetime` text at any other use; on the page); more than eight open nodes of a list, four levels of a tree; `termination` after a write into a node folded back in a loop (older, reached by more programs).

## 6. Process notes
""")
once("## 7. Acceptance\n\n", "## 7. Acceptance\n\nS13's, by its plan's §7: the ten approved programs verify in both modes with no written fold; every new kind of row is killed by a test or has its reason (record 0073, \"As built (S13)\"); the inverse transform is exact; Audits F, FL and U and two re-reads passed; **the full check is not met yet:** §1.\n")
once("Your answers of 2026-12-24 (820 to 822, 824, 826) are in", """**1210. A correct program that verified before S13 is refused now. Leave it to M8, or repair it earlier?** Fails closed; no wrong program is involved. It blocks nothing.
- **The facts.** A new node's link is written only under a flag (`if (have) { n->next = m; }`) and read later as `v = have && n->next->value > 0;`. Then the program writes `CERASTES_UNFOLD` or `CERASTES_FOLD` for **another** list `o` by hand. cerastes now opens `n->next` before the whole statement, without knowing `have`; an unwritten link may hold any address, that of `o` too, so `o` may be open when the written step needs it closed: `permission`, naming `o`. Without a hand-written step nothing
  is reported. No test, example or page has the form; two ways out are tested and on the page (write `n->next = NULL` when the node is made; put the read into an `if` of its own).
- **(a) Leave it to M8 (recommended;** the advisor settled it so, for your review). The page names it.
- **(b) Repair it before M4.8:** the condition in front of the inserted step where it reads plain locals only. New rule text, a new shape for the checker and the lint, an audit round: about half a session.
- Until you answer, (a) stands.

**1208. May the separation check of a record beside its list also stand where only one node can be open?** Fails closed; older than S13. It blocks nothing.
- **The facts.** A function hands back a list and, by a contract of its own, the record that the list's first node owns (`ensures(cerastes_owns_block(s) && cerastes_owns_block(r))`, `return h->rec;`). That is a mistake in the program, and it is never verified; but the report is a "cerastes bug" (exit 3) at a `return` and a false `lifetime` text at a call. Where a function can have two nodes open S13 gives the proper `permission`. With one node open the same check would change the Viper of eight tests (two older than S13: `fnptr_node_payload.c`,
  `fnptr_node_payload_untested.c`) and of four self-test cases. The verdicts should stay (by reading, not run) but for two pins of today's outcome: `own_deep_limit_root_payload_site.c` goes from `lifetime` to `permission`, and one self-test case that expects no such check is turned round.
- **(a) Yes, in S14 (recommended),** which works on the same function: one condition dropped, a new test for the `return`, the two pins changed by your word, a regeneration that may change these programs only.
- **(b) No:** the exit 3 stays, listed in `m8.md`.
- Until you answer, (b) stands as today.

Your answers of 2026-12-24 (820 to 822, 824, 826) are in""")
once("**This file is written on the branch `m4.7`** (which holds `main` as of `5c0ca056`) and reached `main` with it on 2026-12-24 (§2, step 1: the push).", "**This version is written on the branch `s13`** (which holds `main` as of `0becf236`); M4.7's session 7 writes its own on `m4.7`: whoever merges second keeps both sides' news.")
once("2. **Answer 828** when you like (§8; it does not block).", "2. **828 is answered (a) and built on `m4.7`** (its session 7).")
once("3. **Start session 7** in the worktree `m4.7`:", "3. **M4.7's session 7 is running** (2026-12-24; do not start it again; its own handoff names session 8). For the record, it was started in the worktree `m4.7`:")
i = s.index("**828. May a `static` local whose address"); j = s.index("**1210. A correct program that verified before S13")
s = s[:i] + s[j:]
once("(828, §8);", "(828; 824 and 828 are closed on `m4.7`, not in this tree);")
once("which would make 5282 and 1642.", "which would make 5282 and 1642: read both files at the merge.")
once(" Session 7 brings you one list at its start: the tests that 824's fix changes, and 828's if you want that closed too.", "")
once("   **Start S17** when you like: `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17 && claude --agent orchestrator --model opus --effort xhigh`, first message `S17, from Step 0 (.claude/plans/s17-contracts-that-also-run.md)`.", "   **S17 is running** (2026-12-24, worktree `s17`; do not start it again).")
once("(keep `m4.7`, `m5b`, `vlibc-more` and their worktrees);", "(keep `m4.7`, `m5b`, `vlibc-more` and their worktrees); `s13` and its worktree once `main` holds it;")
once("`plan.md`'s order: **M4.7's sessions 7 and 8**", "**First of all: the joint full check of M4.7, S13 and S17** (your 1213): read its commit and its result in M4.7's handoff or `internal/status.md`. S13 closed without a full check of its own; a red `own_*` test, or a red Viper lint over one, is S13's to mend, in the worktree `s13` (kept with its build).\n\n`plan.md`'s order: **M4.7's sessions 7 and 8**")
p.write_text(s)
print(len(s.splitlines()), "lines", len(s), "bytes")

**Proceed after the changes** (documents only). Four answered, none sent back. Blocking: F1 (R3's verdict) and F2 (1421 does not say that it turns a pin).

**Q1. Mostly true; these are not, or leave something out.** No soundness content but F1.
1. **Blocking: R3 is running (your log, 06:10Z), and the text says there was no re-read.** Status "Audits" ("that last repair was not read again"), deviation (2) and "As built" ("re-reads R1 and R2") must carry R3's verdict. "By its own prototype" is wrong too: the global arm (`GB_<name>`) and the relaxed `unfold` order are lint-owner-d's; R2 says of the second "Not in my patch".
2. **Should fix, "As built": "Four forms that the lint refused though ... correct programs" is three:** a `return` behind an inner walk, a test over a temporary (`!t__0`), `while (c->flag)`. The other two (`geti(&c->value)`, a global) occur only in programs that fail (lint-owner-d report 1). The handoff's traps say "two", the status names two and puts the third under deviation (6): use three everywhere.
3. **Should fix, a check that ran late:** plan §6 wants `test_lint_mutate.py` whole before Commit 1. Commit 1 landed on lint-owner-c's lint without it (his report 1, "Not run"); the whole run came at 04:48Z, before Commit 2. Add it to the deviations.
4. **Should fix, four page sentences are out of date, not three:** also `tutorial/sequences.adoc:201-202` ("needs a list segment, which a later version adds"). My report 4 missed it. Correct the handoff's §2 step 3 and `notes/s14.md`, "Part D's pages".
5. **Should fix, a ruling not listed:** `cerastes_strlen` refused in the clause (settled at counsel call 4; only `m8.md` has it) belongs under "Questions settled without the owner".
6. **Note:** no file in `tests/memory` has `while (c->flag)`; only a lint fixture does. I also found no lint run over the pair `own_walk_return_inner_loop_advanced{,_post}`, so "every regenerated file" does not cover it. Name both for session 2.
7. **Note:** the row "block freed" of item 7 (`tok`) loses no test when it is dropped alone; it decides the message only (test-mutator-d report 4). One clause in "Rows and their tests".

**Q2. Yes, after these additions to `notes/s14.md`** (no soundness content; the handoff has 248 of 250 lines).
1. **Audit FL's brief is missing.** The status says the repair "is named for session 2's lint audit", but neither the handoff nor the notes name it. Add R3's result, the break-label rule (0067 item 19) and `s9.md`'s last section.
2. **The merge:** plan §8's list of passages to put back is the planning's. Yours names §2, §3 and §8; add the intro paragraph, the bullet "What S14's session 1 leaves" and 1208's new wording in S13's bullet.
3. **K2's target Viper** (`planning/vpr/`) is older than 1416 and 1417: say that it lacks the link row and `w_r` as well as the `else` package, and add `cmpspike.py` to the tools named (plan §6 needs it for Part F).
4. Say that the frozen builds, the regenerations and the old computer's lane are gone (the lane is built anew), that the next question is 1422, and that session 2's second Fable call is only the scoped re-read of an Audit F finding (plan §5).
Confirmed: `place_give_backs` stands right before `check_program` (`encode.cpp:51317`); `m4.7` has `selftest_cases102.inc`; `joincmp.py`, `keeps-forms.md` and the `not_built` pin are on disk; `build/cerastes` is newer than every file in `src/` and `include/`.

**Q3. Fails closed; fair on the facts and the default, but incomplete.** Settled: (a) stands until he answers. Before it goes out:
1. **Blocking: (b) and (c) turn an existing pin,** `negative/own_walk_limit_block_site_contract.c` (`permission` @ L24), to verified. Say that his yes is his word for that line (invariant 1; 1415 did so). Both also need new rule text in a record.
2. **Should fix: "both tested" holds for the walk only.** For the call, the `unfold` was a probe (`call_site_unfold.c`), the list contract was not run there, and no test pins the call form. The probe `call_site_read.c` shows a third way out: any later dereference of `h`.
3. **Note:** the handoff's closing line puts 1416 in `questions.md` but does not list its section, "S14 session 1".

**Q4. A re-read is owed, and you have started it: wait for R3 before the close-out commit.** The lint decides no verdict, so no wrong program verifies by this repair alone; but it widens what the lint admits, and plan §5 gives every fix a scoped re-read. *If R3 is clean:* write it in and commit. *If it finds something:* a lint fix now needs the lint tests and a new regeneration to lint (yours is deleted), so record it as session 2's first item, unless a correct form that a committed test uses is refused. *Not taken:* leaving it to Audit FL, which comes only after Part F has changed the same functions.

**Checked by me:** one existing `expect:` line changed since 97d618213d (the approved pin); no golden; no Claude trailer; floors 5301 and 1664; no `refs/tmp/s14-*`, no S14 worktree, 0 zombies, 85 GB used; counts against the reports. **From your text, unverified:** the old computer's cleanup, the 35 GB, the 15 worktrees, zombies before.
**Needs:** `S/audit-r3/report.md` (not on disk at 06:13Z).

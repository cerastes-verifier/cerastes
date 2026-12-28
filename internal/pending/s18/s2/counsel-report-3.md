**Proceed after the changes: B1 to B4 block Commit 3. No soundness problem in Part U.** 4 points answered, none sent back. By reading only: I ran nothing (my role allows no verifier runs); runs I would want are named.

**Blocks the commit**
- **B1. Two ways out on the page are wrong** (`memory.adoc`, the two bullets you named; it is user-visible text).
  - "Write no `fold`": `holds_written_fold` (`vir.cpp`, about 4393) counts a written `unfold` too. Whoever drops only the `fold` and keeps `CERASTES_UNFOLD(o)` keeps `C`, and the address, the call, the comparison and the loop still fail. Write: "Write neither a `fold` nor an `unfold` in the function (cerastes places both itself), or, where only a written `fold` of the node fails, leave out that `fold`; or put the use under an `if` with the same condition."
  - "Copy the flag into a local" does not help the forms in the brackets: in `have + 1 == 2`, `b == 1`, `u > -1` and `fp != NULL` the flag is a local already. Write: "Copy the value of the condition into a local before the statement (`+bool h = have + 1 == 2;+`)". `copy_of_memory` in `own_via_cond_ways_out.c` shows that form.
- **B2. Plan §5's static runs have no evidence in this session:** no `static.log`, and `build/doc` is of 15:24 New York, older than the page. Run `tools/static-stages.sh` after B1 and after staging, since `format.sh` reads `git ls-files`. (`format.sh --check` alone passed at 22:54Z; `src`, `scripts` and `tests` equal u2 now.)
- **B3. Runs still open at 23:21Z:** the harness run of the 45 files (its log holds only the start line) and three of five shards of `test_lint_mutate.py` (two OK). `test_lint_viper.py` is green (3,401). R-3's test (a written `unfold` alone) is not in `tests/` yet: land it, both modes, headers again.
- **B4. Lint the new Viper of u2.** The whole-tree lint read `base/vpr`. The drafts were linted on an earlier build that kept Viper for 86 of 90 runs. Lint `pu2/vpr` for the 46 new or moved files and `own_via_unset_link_mended.c`: about 190 files.

**1. The page, otherwise right.** Should fix:
- "the item above" points at the wrong item (directly above is the pointer after a call): "the first item of this list".
- The dropped conditions read as complete. Missing: a conversion that can change the value (`u > k`, signed `k`), a floating variable, a `static` local. Put "for example" in the brackets.
- *Not shown by a run on a function with a written step:* the loop invariant (`h2.c` ran on u1, without a step), and the `if` way out for the loop, the `lifetime` form and the unopened reads. I accept both by inference: with a step the text is u1's (U-R), and where the condition is true the state is the base's, where these verified. The open-node sentence is by reading too; U-R's two probes gave no verdict.
- Shown by runs: the fold, both address forms, call, comparison, memory, global, address-taken, written, comma, freed link, fold above, the root form, and their ways out.

**2. Record, `encoding.md`, `m8.md`.** No contradiction with the code on soundness. Should fix, with this commit:
- `m8.md` 949: the old entry's second line was left behind ("does not assign (...)"). Delete it.
- Item 18's listed limit already ends in a pointer to item 19, but it is in the present tense and says "Pinned", and that pin verifies now. Begin it with "*Until S18; since then only where item 19 puts no condition:*" and name `own_via_cond_limit_memory.c` as the pin.
- Item 19, "pinned by the fold and the address forms": the call and the comparison are pinned too; the loop, `lifetime` and unopened reads are not. Say so.
- Item 19, "What qualifies": `plain_local` also refuses `owning`, `ref_to_uninit`, frozen, zero-filled and compound-literal locals. Add them (the code is the narrower one).
- `encoding.md`, "Checked twice": add that the checker refuses `when` without a written step. R-4's comment in `vir.h`: leave it, and list it for the next source change.

**3. Acceptance of Commit 3.** Met: the flip is the only `expect:` line removed and it verifies in both modes; 2 of 36,938 files differ; refusals and their raw texts are identical (`pu2/compare.txt` is done: 6,932 runs, 0 differ); 11,734 self-test files the same; Audits UL and U-R PASS, U's one blocking item fixed; no new `inhale` or `assume`; no golden file; every form of plan §3 has a test; the message has no trailer. Missing: B1 to B4. Deviation to log: 45 tests, your cap was about 25. Stage by name: the 45 tests and R-3's, the moved file with its deletion, `chain_cond.{c,vpr,vpr.map}`, `selftest_cases111.inc`; not `AGENTS.md`, `.codex/`.

**4. The check.** Your answer to half B is right.
- **`s18` must not reach `main` alone:** it holds `f7956220ce`, where question 2033 (unsound) is open. Neither `status-entry.md` nor the commit message says so; put it in the status entry and the handoff. An own check of `s18` would therefore buy nothing.
- **Prefer:** commit now, write the closing documents while you wait, and let the tree decide at your 02:30Z cut-off, not the clock. Complete means half B's merge with 2033's fix and its re-read, M4.5e3's commit with Audit BL's three lint gaps closed, and call 1's join proofs. Not complete: close at the split point, the check owed to the joined tree, half B named as its owner (it stays open and moves `main`).
- **Machine:** clang4 only if its load is below about 170 (172 threads): 24 jobs, 160 GB, keep-going. At 1,400 to 2,300 it loses runs to time limits, as S15's does. Else this workstation, once the other sessions' runs have stopped: about 10 jobs in a slice of about 44 GB (24 jobs peaked at 87 GiB on clang4), detached.
- **"About 5 h at 8 jobs" is not this workstation's:** the note says it is the old computer's, early December, a smaller suite. No full check is recorded here. Expect it to pass 06:55Z, so close with it running or owed.
- A check red only by time limits: the owner accepted that in S15's session, for S15's check. Half B's leave is for a green one, so it asks him.

**Checked:** the diff of doc, internal, `encode.cpp`, `vir.*`, `check.cpp`, `lower.cpp`; the limit and way-out tests; the audits' reports and outputs; plan §1, §3, §5, §6; the state logs of S15, half B and M4.5e3. **From reports, not verified:** the lint's own diff, U-R's block comparison, condcheck. **Needs:** the results of B2 to B4.

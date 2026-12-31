# Counsel, report 1 (Opus): Commit T, the merges' repairs, what is missing before the full check

**Commit T: proceed, after one short docs run (1.1). Full check: not yet (2.1 and section 3). Point 3's question: settled, yes. Nothing goes to the owner.**
W = the worktree, S = W/build/m4.8/s3. I ran nothing but reads.

## 1. Commit T: no soundness content
(a) **None of the four code places can change a verdict, a mapping or a report.**
- `c_text` is for messages by contract (vir.h, "It never affects the verification"). I grepped its uses in lower.cpp, check.cpp and encode.cpp: the tests that branch on it choose wording (lower.cpp 14492, 14509; check.cpp 7917) or fill another text.
- encode.cpp 41615 (`cerastes_old_`): same `reject`, same category and position; it returns null as before.
- encode.cpp 57421 (`rebuilt`): `elem_addr` makes a fresh node, so the `const_cast` writes to no shared one; `user_spelling` is read only in `elem_place`, `member_place` and `spell_range_arguments`, all texts.
- encode.cpp 3743 (`&` test): a base with arithmetic is spelled by `postfix_operand_text`, `(&a[i]) + n`, so it does not start with `&`; `(&a[0])[k]` is `a[k]`. Correct.
- The `said` walk is in encode.cpp 57438, not lower.cpp. It only reads; the hoisted local and its `decl` are as before.
- Texts are compared in report.cpp: `same_entry` (57) and the `unique` over rendered errors (380). Equal texts could merge two reports of one line and category, or turn exit 3 into an error; neither path reaches status 0.
(b) No wrong way out found. `cerastes_old` is declared for C++ too (cerastes.h 149, 172). The new `const_mem_count_bodyless` advice rests on T's own runs (cm2.c, cm3.c); I did not repeat them.
(c) No category or line moved: 7,713 refusal runs, 0 differ in tag or line; the .map columns differ in the message alone. W's `git diff -- src` equals S/t2.patch; it holds no `expect:` line, no golden, no `inhale`.

Findings:
1. *Should fix, before the commit:* no report shows `scripts/build_docs.sh` and `check_doc_examples.py --html build/doc` after the two quotes in error-messages.adoc (plan §7 asks both with a page). Run them.
2. *Note:* plan.md 499 wants the auditor to read every `src/` diff; the plan's step 2 names only the proof. **Settled:** no audit; with every .vpr identical, this reading stands for it. Log it as a deviation.
3. *Note:* the texts added beyond the plan's A7 list (`old(` to `cerastes_old(`, the `cerastes_old` refusal, `call_without_contract`, the function-pointer text) change maps of existing programs. **Settled** as message wording; name them in the status entry.
4. *Note:* about 20 refusals still tell a C user to write `old(p->x)` (T2's report, "Notes"). Add them to m8.md: the status draft says "met but for four texts".
5. *Note:* stage by path: AGENTS.md, .codex/ and internal/pending/m4.8/s3 are untracked. No Claude trailer (CLAUDE.md).

## 2. The merges' repairs: agreed, with one correction to the brief
The three commits touch check.sh's floors, test_run_tests.py and two `return` lines of lint_mutate.py; J's comparison of every script definition with its row's covers that kind of loss. Nothing more is owed for them.
1. **Blocking for the full check, not for Commit T: the Silicon run of item 4 has ended, red.** S/proof/item4/silicon.log: 483 passed, **7 failed**, rc=1 at 07:41:47Z. All seven are "Silicon was killed by a signal". The kernel log shows memory-limit kills inside that run's own scope at 02:38 New York (12 jobs under 16 GB). By the plan's §2 they are **not measured**: neither a defect nor a pass.
   Six files: array_rows_param_depth3_amounts_wrong, array_rows_struct_elem_loop_wrong (**S19 and S20 both changed it**; its C23 run is the one missing), loop_written_moved_atom_array_read_wrong, own_list_nodes_byref_{break_twice,cell_loop_lost,return_freed}, all in tests/memory/negative/.
   Run these six again in S/side-join1-wt with 3 jobs under the same 16 GB. An outcome other than their `expect:` lines is a finding of the join.
2. The lint over the joined regeneration (lint.log) was still empty at 07:44Z; its `rc=0` is needed too.

## 3. What is missing
**`run_tests.py tests/memory` before the check: right, do not make it. Settled** (no soundness content; fails closed, `main` takes nothing without the full check). It is 11,119 of 15,535 C and C++ test files, and the parts hold it whole. The early warning it was meant to give comes from the proof (every program has its row's own Viper), the 139 programs, first.lst, and wait.sh, which reports the first FAIL line. State it as a deviation. Alternative: run it, hours for the same answer.

Not on your list:
1. **Question 2343 (b): a mutant class for an overflow row that is off by one**, for "a targeted run in the last session's mutation step" (questions.md 5029; m4.8-s2.md 15). viper_mutate.py has no such class, no briefing names it, s22.md does not list it. **Settled:** it goes to S22 by the owner's 2348 (evidence about tests; M4 does not wait). Write it into s22.md and under 2343, and list it as a cut. Alternative: build it now, which holds up the check for no verdict.
2. **The mutation debt of M4.8 session 2's own tests** (m4.8-s2.md, end of section 1: "last session's step 4"; internal/pending/m4.8/mutation/owed-s2/). M2's briefing has S19's and S21's groups only, and s22.md names only 6 of these groups. Same answer: name the directory in s22.md.
3. **This session's own must-fail tests** (2243's and 7a2b4151c1's) are in no mutation list (test-mutator-M report 1 says so). Add those that have Viper to M2's part B, or list them for S22.
4. **§8's end-to-end names are stale for two more rows.** S20: `struct_array_loop_cell_store.c`, and `negative/struct_array_loop_cell_store_wrong.c` for the store in the body. M4.8: `ptr_spec_order_members.c`, and `negative/ptr_spec_order_members_reversed_wrong.c` for the negation.
   Three programs are not in tests/: m4e.c (internal/pending/ma/a2/planning/spikes/models/), box_out.c (internal/pending/s15/s3/programs/), lit_heap.c (internal/pending/s11/s1/base-defects/). s21.md replaces only the F3 half of S21's line: lit_heap.c is still to be run.
   Also there: eight `int` members lent, in seconds, with a Viper file under 100 KB; E10's status 1 with one note; an unlisted note failing in run_tests.py.
5. **The order on clang4.** S/check/README wants our mutation run stopped before `box.sh start`. M2 is to run mutate.py there with up to 48 jobs (about 73 slot-hours) and builds in the check's own lane. Let mutate.py end, or stop it, before the check starts; a test it calls for goes in before the final commit or to S22.
6. **The status entry must name the commit that S10 evaluates** (step 6). Your draft has the field; it is the commit the check ran on.

Before `box.sh start C`: Audit J handed back and closed (no report.md yet at 07:44Z); 2.1 and 2.2 green; Commit T and any repair in; bootstrap in W (T2 found its viper-tokens jar stale); everything committed.

## Checked
Read: the whole diff; reports T, T2, J (2), J2, C, M; the state log; plan §2 and §6 to §9; the "For the join" notes of s19, s20, s21 and m4.8-s2.md; report.cpp's mapping; the kernel log. The 23 categories are done (Audit D, by script).
Taken unverified: T2's comparison output and self-test counts, J2's classification, that each "M8" home is the right one.

## Needs
Audit J's report; the outcome of the six files; lint.log's last line.

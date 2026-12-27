**Proceed after the changes.** 5 questions answered, 0 sent back. Nothing unsound found. Blocking: A1, A2, A3 and the false sentences T1 to T4.
(State read at 12:15 to 12:20 EST; lint-owner3 and queue-l2 were still running.)

## A. Conditions for the commit (question 4): not enough as listed
- **A1. Blocking. Not every new test has run on the final lowering.** il-analyst-l3's order change (build of 10:07) came after mutator-f1a's 104 passes (08:46).
  I compared f1 with f2: 16 test and example files and 21 `fqm_*` files have other text. The runner has since run six of the 16 (facts, facts_wrong, nested, nested_member, unindexed, two_leaves_caller).
  - Not run by `run_tests.py` since: `forall_struct.c`, `forall_struct_error.c` (doc); `forall_struct_leaf_apart.c`, `_leaf_kinds.c`, `_two_leaves.c`; `negative/` `_leaf_apart_shared.c`,
    `_leaf_kinds_value.c`, `_member_wrong.c`, `_two_leaves_value.c`, `_unindexed_wrong.c`. (Auditor T2 ran `_leaf_apart_shared` and `_unindexed_wrong`, in C only.)
  - Of the 21 `fqm_*` files, only `keep_leaf` and `cell_keeps_leaf` were run again (`il-analyst-l3/sil/`); `il-analyst-v/sil.log` is of 08:34. 19 are owed.
  - Plan §7 has both lines: "new and changed self-test cases through Silicon" and "on a build no queued fix replaces". So these runs are inside the budget. The risk is time or a lost verdict, not soundness.
- **A2. Blocking. "They ran in full on l2" is not true yet.** `edg-backend2/queue-l2.out` holds `lint_new` (57 clean) and `lint_st` (5743 clean, 17:17Z); `test_lint_viper` and `test_lint_mutate` had not started.
  No full `test_lint_viper.py` has passed since the first lint-owner's version: lint-owner2's had 1 failure, then the narrowing, then 52 tests only; on l1 two shards of four ended.
  Plan §7 asks for the three scripts before a commit that changes the lint. Wait for l2's two suites, green; then the affected classes, and `test_lint_mutate.py` if touched, on l3's final text are enough.
- **A3. Blocking. The new carrier must be planted in the file that landed.** `other_member_held` (`negative/forall_struct_types_unframed.c`, `permission @ L45`) passes in both modes (`mutator-fin/run7.log`).
  The auditor's plant was on `thr2.c`, never run unplanted. Plant the final file's Viper, lint it and run it: the test's header already claims the result.
- **A4. Should fix.** `internal/pending/m4.5e3/s2/` does not exist, and the record and the notes cite it (reports, carriers, drafts). Put at least the cited files into this commit, or say in the message that they come with the close.
- **A5. Note.** V-0 holds: W's `src/`, `include/`, `cmake/`, `scripts/check.sh` equal `750e51fedb`. The diff of `src/` adds no `inhale`, `assume` or axiom. The only changed `expect:` line of an existing test is F-1's.

## T. Sentences that are not true (question 1)
**Blocking (false in the record or in the owner's question):**
- **T1. "No program reaches the code"** (0082 item 4: "so no program reaches them and no test could"; as built, Audits: "two framing sites that no program reaches had no test"; question 1979: "So no program reached the code").
  Programs did reach it: `auditor-tl/c/n1.c` and `n2.c` wrote both disjuncts (TL S1). What holds is that no verdict could rest on them.
  - Item 4: "so no verdict can rest on them and no test could pin one".
  - Audits: "two framing sites on which no verdict can rest had no test".
  - 1979: "So no verdict could rest on the code (a contract with `owns(*o)` beside such a quantifier did write the extra disjunct) and no test could pin it"; in (b), "tests of a case that no program can state".
- **T2. Item 11, "the row's guard is a `?:` chain that the rule does not match"**: it is the other way round, and it is not the reason for the loaded pointer (`carriers-4.md` (3)).
  Write: "(`g[k] ==> reads(..)`: the clause's guard is a `?:` chain, the row's a ghost, and the rule does not match them; through a loaded pointer the clause itself is refused, by (2))".
- **T3. Status line, "five more limits with their carriers"**: four have a carrier. The fifth, the dropped trigger set, needs none by item 11's own exception. Write: "five more limits, four with carriers and one on which no verdict depends".
- **T4. As built, TL: "which in every emitted row of two leaves was another leaf's"** and notes/m4.5e3.md "in every emitted row of two leaves another leaf came first".
  TL counted 78 of 78 rows with several leaves **of which exactly one is not read by the antecedent**. Add that condition in both places.

**Should fix:**
- **T5.** notes/m4.5e3.md: "took 50 to 60 s where one cell atom took 10 (`carriers-2.md`)". The file says 48 and 59 s with the range, 17 and 20 s with the cell.
- **T6.** The carriers paragraph names `carriers-2.md` and `-3.md` for every row. Add `carriers-4.md` (`keep_unheld`, the place test) and `auditor-tl/report.md` B3 (`postcondition @ L53`).
- **T7.** Item 11's list of refused legal text is short, and its "(drafts: ..)" holds only the two guard forms. Add from lint-owner2's report: `owns(*v)` with `v->t[4]` beside a quantifier (`n2.c`); a pointer leaf to a structure
  with an array member (`g4.c`); a caller of a function with `p + 1, n - 1` atoms. Name `lint-owner2/c/` (`s.c`, `t.c`, `sc.c`) as the source of the three `owns` forms. Give the list a home (session 3 or m8.md).
- **T8.** As built, item 4: "a global array's atom takes the range branch (no test ..)". By 1979's own reason no verdict can rest on this one either. Say so there and in 1979: it stays because it has no code of its own (the range branch of `fq_leaf_site`).
- **T9.** As built, Limits: "doubles the text with each member (question 1528)". 1528's figures (m4.8.md: 25 KB, 90, 394, 1.8 MB, 8.1 MB) grow about fourfold. Write "multiplies".
- **T10.** annotations.adoc: "a pointer to a structure" is wider than the tool. `read_forall_function` refuses a structure with an `owning` or `ref_to_uninit` member, or with an array member that is not a direct array of scalars.
  Add: "whose elements a range may have (xref:memory.adoc#ranges-of-structures[Ranges of structures])".
- **T11.** forall_struct_error.c, header: "leaves it used" is false for a free item. Write "leaves `used` as it was", as the page does.
- **T12.** commit-2.msg: fill `@REREAD@`; "TL: three gaps closed" becomes four with the re-read's; "global arrays as the argument" needs "in a contract" (a loop and a `check` take one today, of scalars). "30 files" stays right.
  Record: `@TL3@`, `@THR2@` (= `forall_struct_types_unframed.c`, `other_member_held`). No Claude trailer on the commit: CLAUDE.md wins over the harness's default.

I found no false sentence in encoding.md, memory.adoc, m4.8.md or the "Tables, session 2" paragraph.

## Questions 2, 3, 5
**2. Fails closed. Settled:** the two sites leave, logged as 1979 for the owner's review; not a stop. No outcome outside a table, no form of the plan's §2 lost, no program's verdict changed (316 programs, f1 against f2).
It does narrow approved rule text, so name it in the status entry beside the rewording of items 3 and 11. *Alternative:* keep them untested, against invariant 2.

**3. No soundness content (a parser's test). Settled: within the plan.** `_m1` is now legal grammar, so that name can no longer be the refused example. The end-to-end refusal is still held by a committed test that did not change:
`test_a_ghost_function_spells_its_root_and_nothing_else` (`hvq_m__1__a_m1_pre`, test_lint_viper.py:10563).
- **A second committed expectation changed:** `FqClassTests` in test_lint_mutate.py (the method's name, the class list, 17 to 34, the file list). lint-owner2 calls it "written this session"; it is in HEAD. It only adds; name it too.
- S2's scope: right. Closing question 440's admission would change a listed admission that is the owner's.

**5. No soundness content. Settled: list them, with these corrections and additions.**
- 30 test files against the cap of 18 (not 31 or 32: `frst` and `thr2` went into `forall_struct_types_unframed.c`), and the two doc examples.
- `bad_item`'s registered L56 became L55 (question 160); the must-verify `guarded` had its body changed twice after its first run.
- The watchdog that killed 88 z3 runs; three TL runs and one T2 run outside `memrun`.
- The two lint expectations of question 3; the record's items 3, 4 and 11 reworded after filing.
- One Fable call (Audit T).
- Owed at the close: the older `internal_inconsistency` (a global structure array's element as a guard). The log says m8.md, which has no change yet.

## Checked
The diff of the documents, pages and tests; every report named above; run logs and file times; f1 against f2 file by file; the framing code (`fq_leaf_cell`, `_site`, `_block`); `member_reads_under_binder`; queue-l2's output.
**From the reports, unverified:** V-0's counts, the rejection corpus, the 652 rows, the auditors' program counts, the plants. I did not review the lint's code.

## Needs
The results of A1 to A3, l2's two suites, lint-owner3's report and its auditor's confirmation. None changes an answer above if green; a red one comes back.

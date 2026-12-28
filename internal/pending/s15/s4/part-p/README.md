# Part P of S15 (record 0078 item 11): how it stood on the branch `s15-part-p`, and LANDED by S15's session 5 as Commit 7 (2026-12-28)

**The owner answered question 1540 with (a) on 2026-12-28** (`internal/questions.md`); session 5 landed the part by the steps below, on `main`'s `9a8af61c23`. What follows is the branch's text of the morning of that day, kept as the record of what was open then.

This branch (`s15-part-p`, one commit over `s15`'s `8416b24f2b`) holds Part P: the address of a `const` object as a pointer's initial value. **Do not merge it before the owner has answered question 1540** (`questions.md` here; the handoff has it in full).
It changes what two existing tests and one self-test case measure, and an `expect:` line changes on his word only (invariant 1).
**So the branch is red by design in exactly these places, and no `expect:` line was changed:** `tests/memory/negative/const_array_reject_ptr_global_init.c` (now `error permission @ L13`), `tests/memory/negative/const_stat_scalar_reject_ptr_global_init.c` (now `verified`), the self-test case `rosg1rej_k12_ptr_global_target` (`src/viper/selftest_cases106.inc`; now accepted).

**If he says (a), to land it:**
1. Merge the current `main` into the branch. If a hunk of `src/backend/encode.cpp` conflicts, the merged hunk is read again (an Opus re-read).
2. The three expectations: `q1540/negative/const_array_reject_ptr_global_init.c` replaces the first test (its header alone differs); `q1540/const_ptr_init_scalar.c` and `q1540/negative/const_ptr_init_scalar_wrong.c` go to `tests/memory/` and the second test is deleted; the self-test case gets a `static` local pointer (`const_ptr_init_rej_static_local_pointer` in `selftest_cases112.inc` shows the program), its name and message the same.
3. Documents: `as-built-7.md` goes into the record's "As built" (without its header; his answer in the T-F sentence; "this commit" by its hash), and the record's last paragraph ("built and audited and NOT in this branch's history") goes; 1540 is closed in `internal/questions.md` and in the handoff's section 8 with his words; 1542 to 1544 from `questions.md` here (not its entry of 1540: `s15` has the later text); `plan.md` row 8.
4. Runs (counsel, `../counsel-report-3.md`, Q3): the three files of `q1540` in both modes at their final paths; the self-test generator with 0 problems; on a new base also the regeneration and the refusals against that base (`../tools/`), and both lint suites; then the full check, joined with another session's where one ends the same day.
**If he says (b):** delete the branch; record 0078 item 11, its line "Parts" and its sentence in item 13 then say "not built", `s15.md` and `m4.8.md` lose what they say of Part P, and 1542 to 1544 fall away.

Audits: P (Fable) failed the first tree and led to the escape rule's fix, P2 (Opus) passed the fix, PL (Opus) passed the lint: `../auditor-report-{3,4,5}.md`. The lint's last three fixes (Audit PL's SF3 to SF5) have had no second reader. The tests of the part passed on frozen builds of this source but for words (276 runs, 32 older pins and one test of Part S among them, then 8 new tests in both modes).

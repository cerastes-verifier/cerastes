# counsel, call 7 (S19 session 2): checkpoint before Commit 3

**Proceed after the changes: finding 1 (the proof must end) and findings 2 to 4 (three sentences). No source line needs to change, and I found no wrong program that would verify.**
Paths: W = the s19 worktree, S = W/build/s19/s2, L = W/src/vir/lower.cpp, E = W/src/backend/encode.cpp.

## Findings
1. **Blocking until done: the proof is not finished.** At 18:17Z S/w3/steps.txt had `st` and `regen` only; `rejtexts` was running and `rejections` had not started. Commit when
   - the refusals equal Commit 2's (S/w2) in tag, line and text, except for the new test files, and
   - `unname.py S/w3/vpr <base>` gives the ten files back on this tree (so far shown on c3's regeneration only).
   What I compared myself, w3 with w2: exactly ten `.vpr` files differ, one line each; no `.map` differs; none is gone; the self-test's old files are unchanged. I read the five C23 diffs: each is `LIVE` becoming `LIVE and WF` over the same pointer.
   **`regen rc=1` needs a line in the state log.** 15 files are missing, all C++20 runs of Part C's early test drafts in d1-wt, which test-mutator-9 later rewrote. No older test is among them. The final 41 passed on d1 itself (S/tm9/run-d1.log: 149 passed, 0 failed).

2. **Blocking (text): msg-commit3.txt says "No program that verified is refused." The record says otherwise.** Item 10 (a): the limit "binds a function that is declared and never called too", and "no *other* program that verifies today is above it". Commit 1's build accepted such a declaration (edg-backend-5 report 2). For a call through a pointer with 257 cells or more, nobody ran whether it verified (C9 report, point 4). Replace with:
   "A function that is declared with such a structure and never called is refused too, where it was accepted before. No other program that verified is known to be refused."

3. **Should fix: the page's way out crashes for the largest structures.** memory.adoc (new lines after 536) says "pass a pointer, and own the members that the function uses". From about 2,000 values, owning a single member ends in SIGSEGV (0086 "Not built"; edg-backend-5 report 2: between 1,984 and 2,048). Add after `(`cerastes_reads(p->total)`)`:
   "From about 2,000 values on, `cerastes verify` cannot handle the structure through a pointer either (a known limit, for a later milestone)."
   The diagnostic gives the same advice (E, `value_cell_reason`). Leave its text and name it in the M8 line of 2238.

4. **Should fix: one sentence of item 10 (b) is not what is built.** "Range bases, counts and a quantifier's argument (item 6) are bound, read by all rows and passed as before." After repair B1, `rows_read_bound_values` leaves range bases and counts alone, so a clause row such as `p[0] == 0` or `1 <= n` reads the written-out expression, unless a quantifier subscripts the parameter (L:25743 to 25747). It has no soundness content: the value is the same. Replace with:
   "Range bases, counts and a quantifier's argument (item 6) are bound and passed as before: the range's own rows read the local, the other clauses keep the expression, and only a parameter that a quantifier subscripts is read from its local by every clause."

5. **Note: smaller gaps in item 10 (b).** Take them with finding 4 if you like.
   - "Every row of the call whose formal it is reads that local too": the use row, and the well-formedness row where the local is a `t__`, stand before the binding and read the expression.
   - "For a value that reads only variables an assignment of one of them": the code also stops at a loop, a jump and a call that writes one (`assigns_read`), and falls back when the assignment is not in the same statement list. All of this is stricter.

6. **Note: staging.** Add by explicit path. `scripts/` (also the untracked `scripts/testdata/quant_positions/`), AGENTS.md and .codex/ stay out; `internal/pending/s19/tools/unname.py` goes in. Nothing is staged now.

7. **Note: for 3L.** Nobody has run the Viper lint over the 41 new tests, so the branch may be red in the lint between Commits 3 and 3L. The message says that the lint follows, which is enough.

## The five questions
1. **Code against record: it matches but for findings 4 and 5.** Fails closed.
   - (a) `signature_vtype` refuses above 256 cells; a function type that is only read is exempt; `indirect_call` refuses at the call.
   - (b) "Every row that reads the local stands behind its assignment" **holds**. Clause rows join all arguments' sets (L:25830 on), a superset of the binding's set, and the binding is created first; the pair rows are built over `written`. For the atom, block, instance and getter rows I rely on the re-read of Audit C.
   - (c) as stated, structure pointers excluded at a pass, at a return and per leaf of a literal.
   - (e) as stated.
   - The wider join (`unsequenced_calls`) and the value that reads memory are both in "Not built".
2. **Page: readable, and true after finding 3.** "Declared or called" leaves out a call through a pointer to a function; adding "also through a pointer to a function" is optional. The loop-pointer sentences and the 20-second figure match the tests and table T-C (`w4_pass`: 20 s and 19 s).
3. **Scope: settled. Naming the edits to the join is enough; undo none.**
   - The plan makes an edit outside the column a stop, "settled by a message to that row's session". None of these functions stands in another row's column, so there is no session to ask.
   - `git merge-tree` of d1 against s20, s21, m4.8, s15 and cxx-library: `lower.cpp` and `encode.cpp` merge clean everywhere. The only source conflict is the include list of `src/viper/selftest.cpp`; the rest are documents and the lint's lists.
   - At the join, `loop_written` relies on `scan_assigned`. If another row narrows that function, the cost is an exit 3, never a proof, because the set only adds an asserted conjunct. Put that sentence in the handoff passage beside the six names.
   - *Alternative:* undoing `aggregate()` or `indirect_call` brings back B2's lost `permission` error or S2's false refusal.
4. **Message:** change finding 2's sentence. Also "where the tool crashed" is true only of the far larger ones; write "where the tool crashed or gave no answer". No Claude trailer: correct for this project.
5. **Anything that stops the commit:** only finding 1, if its result is not as expected.

## Checked
- Read: the diff of `lower.cpp`, `encode.cpp`, the self-tests, page, record, encoding and tests/README; both audit reports; the reports of C9, edg-backend-7 and test-mutator-9; the plan's §2 and §3; the headers of all 41 tests and nine of them whole.
- `src/` differs from the frozen d1 by one comment only.
- No existing `expect:` line changes in this commit: the only tracked file changed under tests/ is README.md. No new `inhale`, `assume` or axiom.
- Audit C's blocking items B1 and B2 are closed (its re-read, and 58 of 58 of its programs as expected on d1). Its should-fix 2 is in the tree (`call_cond_index_store_clause` and its twin).
- `unname.py --test` is ok (I ran it).
- From the reports, unverified: every Silicon verdict, the native runs, the clean docs build, the crash sizes.

## Needs
- The end of S/w3/steps.txt, the comparison of `S/w3/rejections.txt` with `S/w2/rejections.txt`, and the `unname.py` run over S/w3/vpr. If a refusal of an older test differs in tag or line, stop and send it back to me.

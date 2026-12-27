# Counsel report 4: before Commit 2 (Part F), and question 1607

**Proceed after the changes** (1 blocking, in a record; the code and tests are fit). Question 4 goes to the owner, with a second form that he has not been told of.

**1. Is anything of the plan's Commit 2 missing? No.** Every item of plan lines 240-245 has its test or its page; Audit F passed; no `expect:` line is removed or changed in the diff.
- Note, for the close's deviations: the flip was done otherwise than plan line 119 says. The old file keeps its line and loses its c23 mode; `tests/memory/fnptr_own_struct_contract.c` is the program that verifies.

**2. Untrue sentences**
- **Blocking: 0011, last paragraph** (the builtins). Audit B item 1 refutes three of its statements: "No wrong program is known", "harmless, by the same reason" (a paste and `-D` each verify a wrong program), and "EDG and g++ evaluate it, clang does not" (cerastes on EDG's IL verifies `r == 1` where g++ returns 2). Take the paragraph out of Commit 2 and file it, corrected, with Commit 3's code (invariant 6 still holds); drop the message's paragraph on 0011 too. Or correct it now.
- Should fix: **0007:313-316**, "Known gap (first-declaration marker, M5b)", still reads as open. Add "closed 2026-12-26, see the amendment below".
- Should fix: **the message**, "66 pairs, before and after, give the same Viper". T-F says so only where both orders are accepted (`p[0]` and `*(p + 0)` are refused before and verified after). Write "wherever both orders are accepted".
- 0006, 0076, `verifying.adoc`, `memory.adoc` and `annotations.adoc`: I found nothing untrue against Audit F, T-F and the G2 report.

**3. Fit to commit once the proof passes? Yes, with item 2's blocking change, and:**
- `build_docs.sh` is owed: `orch/docs.log` is from 16:12Z, before these pages. I found no static-stages run on this tree either; run both on the final tree.
- The proof is of c2b `26d238491c`. The tree differs from it only in five page, record and note files, so it stands if `src/`, `tests/` and the examples stay as they are.
- `internal/notes/m5b.md` item 9 cites `internal/pending/m5b/p1/test-mutator-3-report-2.md`, still untracked: add it. Fill `@PROOF@`.

**4. Question 1607: unsound, so the owner's. Rule (a) is right for its form and does not close the class.**
- *Right for its form.* EDG makes the dimension on the function's scope for every run-time bound in an expression and only leaves out the statement (`declarator.c:5135-5165`, `il.c:17584-17605`). In edg-backend-I's probes (about 190) every C++ program that EDG accepts and g++ evaluates has a dimension: `sizeof`, `typeof`, `decltype`, `noexcept`, `alignof`, `__is_same`, a comma, a cast. g++ evaluates even in `0 && sizeof(int[n++])` (p60) and in the untaken arm of `?:` (p61), so refuse on presence, never on "would it be evaluated".
- *Not closed: `edg-backend-i/p/u05.cpp`* (its notice of 18:12Z: verified, g++ evaluates). EDG folds the bound by running a lambda that asks `std::is_constant_evaluated()`; g++ gives up at its loop limit and runs it. No dimension exists. **Tell the owner now, as part of 1607:** the 15-minute default for (a) must not count as an answer to this form.
- *What would close it, fail closed (his decision):* also refuse `std::is_constant_evaluated`, `__builtin_is_constant_evaluated` and `if consteval` in the program's own code, lambdas in a folded bound included. Without such a query a folded call has no outside effect [inferred]. I found no rule on the name in `src/backend`. Whether the IL still holds the folded lambda's body is not determined; if not, it needs the identifier scan, which misses pastes and `-D`.
- *For the briefing:* `a_vla_dimension` has its own `position` and a `has_size_statement` flag (`il_def.h`, 11139 ff.): use them for the report's place and for "one report". Keep specification functions in (probes s07 to s09 have dimensions).
- *C, "change nothing":* it rests on the auditor's two twins only. Any of the ten C forms that a compiler evaluates and cerastes verifies is unsound too: to the owner at once.
- *Record 0020* (lines 16 and 127-130, "they are never evaluated") is untrue for g++ with a run-time bound: correct it with Commit 3.
- *Does 1607 hold up Commit 2?* No: the hole is at the old pin too, and the two flags do not touch it.

**Checked:** the diff, the reports named, plan lines 112-126 and 236-256, 0006/0007/0011/0020/0076 at the places cited, EDG's source, edg-backend-I's probe tables. **From the reports, unverified:** every run (81 checks, Audit F, Audit B, u05's `verified`).
**Needs:** the proof's verdict (at 18:13Z the self-test, regeneration and rejection record had rc 0; texts, listing and the comparison were still to come); edg-backend-I's report.

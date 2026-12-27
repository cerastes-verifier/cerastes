**Proceed after the changes: go, once sweep 3 is clean and items 1 to 3 are done.** I found no source reason to stop. 4 questions answered; 1617 sent back, since it is the owner's.

**Before the commit**
1. **Blocking: 1617 is not yours or mine to settle.** `internal/questions.md` says "Settled as (a)" for something it calls UNSOUND, with no fail-closed option. The 15-minute rule does not cover that. The state log shows neither the owner being told nor the "line announced with 1615". Put 1617 to him now as its own question, and write "open, stated meanwhile". The commit need not wait for his answer, because it only adds refusals.
2. **Blocking: three texts claim more than was found (your Q2).**
   - **`verifying.adoc`, "One form is a known gap":** there are several. `f05` (`noexcept` of a library call) and `u01` (a type picked by a constant) have no `N` from such a value. Write "One kind ..., for example", and name `noexcept`.
   - **`verifying.adoc`, "Three such types":** write "at least three". Only 78 were compared, and `years::rep` was not run. Add that `catalog` goes wrong without `sizeof` too.
   - **`questions.md`, 1614, last sentence ("takes the place of ... for every constant that the IL holds"):** 1616 refutes it.
   - Record 0020 items 5 and 6 are honest.
3. **Blocking: evidence and numbers (your Q3).**
   - `6,399` is sweep 5's; sweep 2 had 6,398 plus the mismatch. Take the message's numbers from sweep 3.
   - `internal/pending/m5b/p1/proof-c3.txt` calls sweep 5 "the final source". Replace it with sweep 3, and keep "no readings sweep".
   - "The old pin verifies each program": I found no pin run for `dropped_case`, `g_arr_cmp` or `k33`. Write "those run on it", or run them.
   - "The owner chose to close them": 1611 and 1614 were settled without him.
   - The title's "no longer taken on trust" is too strong beside 1616 and 1617.
   - Fill `@TESTS@` and `@AUDIT@`.
4. **Should fix:** `handoff-passages.md` lacks 1617 (§5) and lists only 1602, 1606 and 1611 as settled without him; add 1614. `orch/self-c3.log` is not on this machine; copy it. The green static log is `static-c3b.log`; `static-c3.log` is red.

**Q1: yes, covered, with one thin spot.** The index's `encode.cpp` equals READY-3 byte for byte, and the driver files I compared equal K's. K's fix of Audit K's item 1 (`begins_or_ends_statement`) was in Audit N's diff, but N's report never mentions it. I read it: it does what K asked, digraph `<%` included, and is pinned by `reject_statement_expression_no_semicolon_wrong.cpp`. That is enough.
**Q4: yes, no further audit.** No soundness content. I read `increment-order.diff`, which equals the unstaged diff. The refused set is the same union as before; only which report comes first changes, and past depth 32 it now refuses. In `bound_form` an unlisted operand is still refused. After it, stage `encode.cpp` and rerun on READY-4: format, `--validate`, `--check-headers`, `reject_sizeof_std_array.cpp`, and the `sizeof`, `alignof` and bound tests with test-mutator-6's additions. The self-tests now running on the old computer are on READY-3 (same hash), so say so in the message; the joint check covers READY-4.
**Q5: go on top.** vlibc `3d992b4` has no mode query, statement expression, `case` or type builtin in `include` or `src`, and every anchor in `c4-docs.py` still matches W once. The test to watch is `tests/vlibc/negative/abs_call_constant_cxx.cpp`: the front end folds that call, so its category or line could move. If it does, change the order in the code, not the `expect:` line. Commit 4's message says three existing tests change; add 1613's three.

**Checked:** audits 10 to 12 and 14 to 16, sweeps 2 and 5, the message, the documents' diff. The staged diff removes no `expect:` line and adds no `inhale`, `assume` or axiom in `src`. 113 files are added under `tests` and `scripts`, as listed.
**Taken unverified:** the test results and native values in the agents' reports.
**Needs:** sweep 3's compare with UNEXPECTED 0, and the end of `~/cerastes-lanes/m5b.in/self.log` on the old computer (still running at 00:11Z).

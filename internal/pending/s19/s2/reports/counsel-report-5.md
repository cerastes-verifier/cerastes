# counsel, call 5 (S19 session 2): 2240 and 2241

**Two questions; none settled by me, both sent back with an answer: 2240 to the orchestrator (not (a) as written; a narrower repair (c), else (b)); 2241 is the owner's, and (b) is the right way to ask. No soundness doubt in either.**
Paths: L = build/s19/s2/c-wt/src/vir/lower.cpp; Sil = third_party/silicon/src/main/scala.

## 2240
**Soundness:** fails closed under every option (only asserted rows change).
**Answer: to the orchestrator. Do not build (a) as written.** It can refuse a program that verifies today, which is a stop of the plan (line 134).

1. **The brief's fact about `r = q;` is wrong.** `stmt()` lowers `Decl` and `Assign` in one case (L:28763). For a local whose address is not taken, both use `full_expr(.., is_ptr)` without `WF` (L:28803, default at L:27623). `r = q` inside an expression has none either (`assign_value`, L:26347). Only the address-taken cell has it, for both kinds (the `true` in the same case). So a condition on the initializer alone leaves `int *r; r = q; sinki(r);` in exit 3.
2. **Why (a) can refuse a right program.** At a call or a `return`, `WF` is demanded anyway (callee's `requires`, L:41568; result, L:31941), so C6's E5 only turns exit 3 into an error. At a copy nothing demands it. An invariant that only orders the pointer gives liveness (one block) but not `q == loc(block_of(q), offset_of(q))`: record 0065 item 13, D2; `ptr_order_statement`, L:8829; the page allows such invariants (memory.adoc 1743). By reading, not run:
   `int *q = a; INVARIANT(a <= q && q <= a + n) while (q < a + n) { q++; } int *r = q; return r - a;`
   verifies today and would get a false `lifetime` at `int *r = q;` under (a). A regeneration cannot clear this: it shows changed text, and the tree may not hold the form.
3. **What I recommend, (c):** no row at the copy. Let `loop_written_` (L:25284, L:25313) also take a pointer local that is given a `loop_stepped_value` (declaration, assignment, assignment inside an expression), repeated until nothing is added. `sinki(r)` and `return r` then state `WF` where it is demanded anyway. It covers chains, does not edit `stmt()`, and stays inside the helpers E5 added. Consequence: `y_copy.c` should give two `lifetime` errors (line 19 for `q`, line 20 for `r`), so its test needs both lines.
   It adds a clause to item 10 (c) ("or a pointer local that got its value from one"), so the choice is yours, not mine. Accept it only if the newly changed units are all passes or returns, all keep their verdicts in Silicon, and `unname.py` gives them back; and have it in before Audit C.
4. **Else (b)**, which is the plan's own rule for a form outside the scope (lines 135 to 136): M8, naming both `int *r = q; sinki(r);` and `r = q; sinki(r);`.

**Not in the brief:** `loop_stepped_value` answers false for an assignment used as a value (its `default`, L:25344), so `sinki(q++)`, `sinki(q = q)` and `return q++` look like the same exit 3 inside "passed or returned". Probe `if (q < a + n) { sinki(q++); }` after the loop above; the repair is one case (`yields_old ? b : a`, vir.h:534).

## 2241
**Soundness: no soundness content; your reading is right.** An overflow cannot count as "verified":
- A method's task logs and rethrows every `Throwable` (Sil/verifier/DefaultMainVerifier.scala:287); `flatMap(_.get())` waits for every method, so the error comes back as an `ExecutionException`.
- A parallel else branch is always waited for, and its exception is printed and rethrown (Sil/rules/Brancher.scala:235, `alwaysWaitForOther`).
- `Silicon.scala:210` rethrows an `Error`; `runMain` starts from exit code 1 and sets 0 only on success.
- I found no handler on the proof path that turns an `Error` into a success. `Producer.scala:163` returns `Unreachable` only for an `IllegalArgumentException` with `False` proved.
- The driver is a second barrier: one banner, one success line, no other line, exit 0 (src/driver/silicon_output.cpp:269 to 283), with stderr in the same pipe. The run at 128m ended "did not produce a verdict (exit status 1)", exit 3.

**Answer: the owner's; ask as (b), default (a) until he answers.** (c) is out for S19: the option is a stop and `silicon.cpp` is in no row's column.
**Correct the proposal before it goes to him:**
1. It is not one line. The value also stands in src/driver/selftest.cpp:407, silicon.h:44 and 53, scripts/run_tests.py:3238, scripts/viper_mutate.py:933, scripts/test_run_tests.py:280, 1196 and 20339, and record 0011 item 11 (line 622). `run_tests.py` and the driver must agree. (`viper_tokens` has its own; it can stay.)
2. `-Xss256m` was not run; 160m, 192m and 1g were. M4.8's session runs `c3_static8.c` at the chosen value.
3. It moves the limit, it does not remove it: rows grow as calls x statics (7 statics, 745 lines, pass at 128m and fail at 96m; 8 statics, 954 lines, pass at 160m). Deeper runs also use more memory (6.3 GB at 160m on clang4), which counts for the number of parallel runs.

**The alternative, (a) alone:** nothing is lost in soundness, but any long `main` with calls keeps ending in exit 3 with no hint of the cause.
**To fix at the close:** 0086 "Not built" (line 104) still says "S19's Part C takes it up"; the state log (14:33:46Z) calls this question 2239, which is now another question.

## Checked
The plan's lines 105 to 136 and 168; 0086 item 10 and "Not built"; 0065 item 13 and D2; the code cited; `y_copy.vpr` and its log; C6's two reports; Silicon's sources; the driver's parser.
From the reports, unverified: C6's regeneration (74 files) and 74 of 74 verdicts, the stack and memory figures, and that the pinned jar is built from these sources.

## Needs
- One run on `S/frozen/c1` of the program in 2240 point 2 (expected: verified). If it does not verify, tell me: the case against (a) then rests on point 1 alone.
- One run of the `sinki(q++)` probe (expected: exit 3).

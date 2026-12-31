**Verdict: proceed after the changes.** There are six blocking items. "Read" means I read the lines in W. I ran nothing, so the verdicts of my programs are inferred from the code.

## BLOCKING

**1. In modes `Call` and `Ret`, the commonest clause shape skips the new rows (§5.1 items 3c and 3d).**
- Both loops do `continue` when the clause holds an atom and `always_true(v.e)` (read: lower.cpp 26194 on, 32660 on). `always_true` holds for `x || true` (read: 371-400), and atoms lower to `true` there.
- So a row emitted where the value row is emitted never appears for `p == NULL || <atom>`.
- Program that would still verify: `void f(int *p, int *q) REQUIRES(owns_block(p) && owns(*q)) ENSURES(p == NULL || cerastes_owns(*q)) { free(p); }`. The same holds for a callee's `requires(s->next == NULL || owns(*t))`.
- **Repair:** §5.1 says the rows are taken from the clause's scratch right after `pure_full` and before that `continue`. Add this program and its `Call` twin to T-0. Copy only the use rows, because the scratch also holds rows that belong to `f__wf`.

**2. The `cerastes_old` exemption (2409) reopens probe a2, and 2409 and 2410 were not the planner's to settle.**
- As worded, "an operand under `cerastes_old`" exempts `ENSURES(cerastes_old(p) != NULL)` after `free(p)`. A parameter in an `ensures` already means its entry value, so this is a2 respelled. `q == cerastes_old(p)` with a dead `q` is exempt too.
- The stated reason ("a value did not change") covers neither.
- The Context calls every planner settlement "stricter, or no soundness content", while 2410 and §5.6 say "Not fail-closed". Such a question is the owner's.
- **Repair:** exempt only `X == cerastes_old(X)` with the same place on both sides, which is what the encoder splices for `not_invalidating` (read: encode.cpp 10165 on). Anywhere else, ask the row for the old value in the return state. Put 2409 and 2410 to the owner with the approval, "not fail-closed" first.

**3. Item 3d does not say in which state the call row stands, and it breaks double-free tests.**
- *State:* the value row is emitted with `&pre.ex`, after all of the arguments' effects (read: 26240 on). A liveness row with only the clause's own dependencies could stand before a `free` in a sibling argument and pass, for a pointer read from memory.
- *`free`:* the call skips the argument's own use row when the callee `deallocates` (read: 26118-26121), so a second free is only `invalid-free`. vlibc's contract is `__ptr == nullptr || cerastes_owns_block(__ptr)` (read: vlibc/stdlib.h 51). With item 1 repaired, 3d asks `lifetime` there, because no argument row covers it. Up to 123 test files that expect `invalid-free` could gain a second error.
- *Access:* `ptr_use` also registers a read of the liveness cell (read: 8785 on). In a clause of a call that takes the block, I expect false `unsequenced` rows.
- **Repair:** write into item 3d: `&pre.ex`; no registered access; the parameter of a deallocating callee is exempt, as at 26121.

**4. Function-pointer types: T-D's premise is wrong for `ensures`.**
- "The rows are the caller's" holds for the arguments. The type's `ensures` is proved inside the dispatcher (record 0076 item 5; read: `ret`, then `postconditions`, 30259).
- There `ptr_use` returns at once (8766). Rows of a branch get the category `function-type` at the conversion's line (read: `function_type_rows`), which `rowsonly.py` would refuse.
- So an implementer that frees `p` satisfies a type whose `ensures` says `p != NULL`.
- **Repair:** state it as item 3f. The dispatcher asks the uses of the type's `ensures`, but not those of an implementer's `requires` on plain parameters, which would be false alarms. Admit `function-type:lifetime` in `rowsonly.py` and in the lint.

**5. Where a `Call` or `Ret` row is reported is undecided, and the tests are pre-registered on it.**
- Item 2 says "at the operand's line". For a callee's `requires` that is the callee's clause, possibly in a library header, so two calls or two `return`s cannot be told apart. Today's rows stand at the call or the `return`, with a note at the clause (read).
- **Repair:** use the call or `return` with a note at the clause. Then change "at the clause's line" in §5.4 and "at a line inside an annotation" in `rowsonly.py`, which would refuse these rows.

**6. "Start now" overcommits the workstation, and S10's share does not add up.**
- Handoff §1 leaves other sessions 4 runs and 12 GB in all while the check runs, and says to leave clang4 alone. The plan takes 9 runs in 26 GB plus 6 in 20 GB beside the check's 36 GB, on a 58 GB machine, and opens clang4 lanes. `pgrep -c java` below 20 does not bound memory.
- Within S10, three instances at 3 runs each use all 9. Nothing is left for the corpus lane or for confirmations that overlap wave 2.
- **Repair:** until the check ends, both rows together get 4 runs and 12 GB, and no clang4 lane. Afterwards: instances 2 runs each, corpus 1, confirmation 2.

## SHOULD FIX

**S23**
1. **Measures are in no item.** A loop's `CERASTES_DECREASES(end - p)` is lowered in mode `Inv`, where `ptr_use` returns (read). Add loop measures to 3b, and function measures to 3d or 3e.
2. **Item 3e omits a `pure` function's own `ensures`** (lowered in mode `Method`, no state; read: 45660 on). `pure_ensures_left_of_or` in `forall_reject_pointer_elements_opened.c` therefore has to stay refused. Name it in §5.5.
3. **Item 4 names only `a[i] != NULL`.** `a[i].next != NULL` (`forall_reject_pointer_reads_opened.c`) needs the same row before Part E lifts its refusal.
4. **Elements of a received array have no evidence a user can write.** `ENSURES(forall(nn, p, 2))` over a parameter array becomes a `lifetime` with no way out. It fails closed: state it in §5.6 and pin it. The outcome table's row (iii) would otherwise stop the part.
5. **§5.4's outcome table lacks rows** for: verified becoming a time-out or "not measured"; a new exit 3; a built self-test case whose expected errors change, which §2 makes a stop; and a right contract that `f__wf` now refuses because its non-null clause comes later or is missing.
6. **`rowsonly.py`** must also compare the maps, equal after renumbering. Inserted rows shift every later Viper line, and the map is keyed by that line (read: posmap.cpp). Built cases have synthetic C positions, so "inside an annotation" cannot be decided for them.

**S10**

7. **"Known class" can bury a real finding (§3.1).** It covers the whole of handoff §5, m8's list and every "Not built", the finder decides, and the confirmer never sees those lines.
   - Handoff §5 says no wrong *executable* program is known through several of these entries. So make the rule: a verified program with witness W1 or W2 is always a finding, unless the entry names that same program.
   - Give the confirmer every "known class" line with its program.
8. **Substitute check.** `/tasks` is an interactive command. The harness's transcripts record the model of each message (`"model":` in `subagents/*.jsonl`; I looked at one). Check that field for the smoke test and again at each hand-back, not only the "switched to" line.
9. **Nothing enforces the directories.** The agent has `Bash` and `Write`. Make the frozen build read-only with a checksum list. After each instance, check `git status --porcelain` and the checksums.
10. **§3.5 contradicts itself.** The confirmer gets "only" the findings' directory, yet samples ten ledger lines. The findings also carry cause and fix, which is the evaluator's reasoning. Hand over the program and claim first, the rest after the verdict.
11. **Legwork given to Mythos:** the full bug-file format, the suggested fix, and "the tests whose verdict a fix would change". Leave it the program, the claim, the missing row and its line. The confirmer and the orchestrator write the rest.
12. **A repair commit on `m4.8` after the start is not handled.** §2 covers only the start, and §4's Step 0 merges `s23` alone. Add `git merge m4.8` to that step.

**The fix protocol (§4)**

13. An orchestrator cannot yet follow it for a `lower.cpp` finding with a lint rule and a page. Missing:
    - the page with a tested example in the same part (invariant 8), and `internal/encoding.md`;
    - what to do when an existing test's verdict changes (refer to §5.4's table);
    - who tells the lint-owner the new row shape, and that lint's own audit.

**Documents**

14. Handoff §1 says "no code goes on top of `m4.8`" until the check is green, which forbids S23. `orchestrator.md` allows starting from the joined tree. §8 step 5 must remove that sentence.
15. `internal/cerastes_bugs/README.md` does not list the evaluation as a source, and its index table needs a row per file. Add both to §3.5.

## CHECKED AND FOUND RIGHT

- **State at a call and a `return` (read):** the permission rows I read there are asserts, not exhales, so the state still holds everything. At a `return`, scopes end before `postconditions`, so an ended local is dead there.
- **Loops (read 38890-39620):** entry and one back edge are complete. Every `continue` lands before that edge, the `for` step precedes it, and predicate loops emit the framings once and clear them.
- **`keeps` (read 28786):** its pointer comparisons are already lowered as a `check` where the wand is packaged. Say so in item 3.
- **`do_once`** (read 42650): mode `None` with `annot_` set, as the plan says. Its measure is lowered without `annot_`.
- **Item 5 and record 0088 item 1d:** compatible, since classification is by node. Orderings in `pure` bodies, quantified functions, measures and under `cerastes_old` are already refused (1c), so none is missed. `!(end < p)` in an invariant is inductive.
- **Predicate arguments:** one parameter, whole liveness cell beside the instance (0069 items 1, 4, 5). An exempt argument cannot be dead.
- **Range atoms** hold the liveness share even over zero elements (0060; encoding.md).
- **Globals and `argv`** have their disjuncts in the row (read).
- **Kept walks:** I found no test whose invariant compares the list's head, only the cursor.
- **Part E's counts:** the thirteen files hold the rejection counts the plan lists.
- **Tools:** the paths named in §2 that I looked for exist, as do gcc 16 and clang 21.
- **Fable:** at most two calls a session as assigned; none implied in S10 session 1.
- **Size "2 (3)":** optimistic. Four parts, each with an outcome run that can wait on the owner; I would write 3.

## NOT CHECKED

- `check.cpp` and `encode.cpp` beyond the lines named, and `lint_viper.py`.
- T-P's question, and a pointer variable that holds a string literal's address.
- Whether annotated programs build under the sanitizers. Note for the bench: run-time contracts do nothing in a `.c` file compiled as C23 (`run_contracts.py`, header), so it needs the sweep's C++ reading.
- The `verifying.adoc` line numbers beyond five spot reads, and the start-up reading size.

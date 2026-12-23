<!-- The planning of M4.7 (2026-12-21). An advisor read: the advisor's cold read of the draft plan (before the owner's answers 714 to 716). Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

**Verdict: proceed after the changes.** One unsound flow and one unsound reading in §2, and one answer the planner cannot settle. Of the five questions: Q2 settled; Q1, Q3, Q4 and Q5 need changes, with three points the owner's. Nothing was run; findings come from the records and code.

## Findings, most serious first

**1. Blocking, unsound as written, the owner's (items 2, 3, 5, 7).** "any other value stands for a function of another unit" is false. Another unit may convert an external-linkage function of *this* unit to K and hand it back through a global, a cell or an argument. This unit's dispatcher has no branch for it, so `fnptr_ext_<k>` frames its `static` locals. Implicit atoms follow `edges_` only (`encode.cpp:18994-19062`, `:25620`; record 0041 item 12).

```c
int g(int x) /* external; K's signature and contract */
{ static int n; n = x; if (x > 0) { hook(0); check(n == x); } return 0; }
```

With `hook == g` set elsewhere, the inner call writes `n`, yet the `check` verifies. The cycle g → pointer → g holds no foreign function, so record 0013 item 5's limit does not describe it either.
- **Recommended default (fail closed):** append to item 7: "At completion, `fnptr_ext_<k>` counts as calling every function of the unit with external linkage, a verified body and K's signature that is not an implementer of K: their implicit atoms pass through it and the dispatcher."
- **Termination:** refusing the cycle as well is sound, but refuses any external K-shaped function that calls through K. Stating it as a limit in 0013 item 5, 0041 item 3 and the page is the alternative. The owner chooses.
- Add an S62 (a) twin and an Audit A line.

**2. Blocking, unsound if read as bodied (item 1).** "with every form a declared function's contract may hold" does not say which rule set. `fnptr_ext_<k>` *assumes* K's `ensures`, so an instance there is the infeasible state of record 0069 item 4, and rule P (decision 0037 item 12) applies. Replace with: "under the rules of a contract on a function **without a body** (no predicate instance, rule P, no marker), and a bodied function's where narrower." Add pins to Part B and a line to Audit B.

**3. Blocking for approval, the owner's (706).** Answer 702 was given on a text saying "nothing is assumed (no axiom, no trusted method)". A trusted method per type changes that premise, so it cannot sit under "Settled by the planner". Ask it in full at approval: what is trusted, where the user is told, and the alternative (the closed list, which verifies vacuously). Record 0011 item 9's success line should say whether it changes.

**4. Should fix, cross-unit unsound (P94 (a), (d); item 6).** "lost in a position → that position reads a plain type and its pin says so" silently drops a written `requires`; another unit keeps it. Replace with: "lost in a position → a function type there whose signature equals a contract type's of the unit is refused; if that cannot be told, stop."
- P94 (d): add "a typedef redeclared without its contract still reads the contract everywhere, else refused."
- Item 6: add "K of an expression is its VIR value's `IntType`, never the IL expression's type."

**5. Should fix (item 7 against the code).** "it has an edge to every implementer in the encoder's `edges_`" cannot be built as written. `edges_` is keyed by `a_routine_ptr` (`encode.cpp:487`), and `add_static_local_atoms` walks `fns_` by routine; the dispatcher has none. It fails closed, as a false `function-type`. Replace with: "At completion each function that calls through a pointer to K gets a marked `edges_` entry to every implementer with a verified body; a routine on a cycle holding a marked edge is refused; the dispatcher takes the union of its implementers' implicit atoms." Add a P94 (e) row.

**6. Should fix: session 1 and the estimate.** M4.6's session 1 had this hours table and ended at Commit R after a compaction 1 h 30 min in (`internal/status.md:532-543`). This one adds FP, a 5-run cap and a synthesized function with a body, which has no precedent (`heap_view` is bodiless).
- Replace "Part A to its audit by 10" with: "Part A's tests pre-registered only; Part A is session 2's."
- State "8, likely 10" to the owner.
- Move S62 (c) to Step 0. The second il-analyst is idle after (a), and a stop on 701 then surfaces four sessions earlier.
- Drop records 0070 and 0069 from session 1's start reading.

**7. Should fix: the shared machine (§0).** The cap is 12 for the machine (handoff §4, line 103); session 10 may use all 12.
- Replace "at most **5** verifier runs" with "at most 5, and never more than 12 minus the runs `pgrep` shows."
- The watchdog is user-wide, and its emergency rule kills the largest Silicon JVM of any session (`watchdog.sh:22-26`). Replace "one per session" with "one per machine: start none while session 10's runs."
- Name a box lane of M4.7's own; the recipe's `~/cerastes-e1e2/base` is session 10's.
- Say what the close does when neither machine may run the check: it waits.

**8. Should fix: Merge M.** "`internal/handoff.md`: main's text" leaves a cold restart with no M4.7 state. Replace with "this branch's text, main's §2, §5 and §8 folded in at once." Add to the conflict list what session 10 has open now: record 0011, `scripts/run_tests.py`, `scripts/test_run_tests.py`, `src/driver/selftest.cpp`, `internal/encoding.md`, both pages.

**9. Should fix: audits before commits.** Commit R is cut by hour 6 but "read with Audit A" at hour 10, and Part E has "No audit" though it edits `register_attributes.cpp`. Both contradict `plan.md:485-486`. Give Commit R a 20-minute scoped read before it, as M4.6 did, and Part E's guard a 15-minute read.

**10. Should fix: `&x` in Part N.** Item 14 admits only `&v->m`, and today's rule wants variables whose address is not taken. `nodes_filter(&head, p)` on a local is the first call a user writes, and it is in neither list. Offer it to the owner with its cost, or add it to §1 with a pin. Add S62 (c) twins: a recursion that does not shorten the list, `assert false` under `*n == null`, and a stale read of `*n` after the call.

**11. The owner's, offer at approval (707, 710).** A declared-only function that takes a function pointer is the commonest use: the user's own multi-file callback API, `atexit`, `signal`. It is fail closed, but it narrows without having been asked. `qsort` and `bsearch` stay out through `void *` regardless. Also say that a `const` structure of function pointers (an ops table) is S15's.

**12. Notes.**
- **No cut list:** every cut is then the owner's. Suggested order: range atoms and quantifiers over a mutable table, then `const` tables, then results.
- **Part P adaptations not stated:** `map(struct list*, void* f)` passes the designator through `void *` (`functions.c:149`, `:190`); `nodes_ith` is used before its declaration (`:84`); `&(*n)->next` (`byref.c:76`).
- **Tests:** add a call through a pointer inside a loop to Parts A and R.
- **Consumer:** `g(*n)` "in the contract" names none.

## Questions

1. **Unsound in one flow (finding 1) and one reading (finding 2); the rest holds.** I do not agree with "sound as written". Ids, `calloc`, unknown globals and the read-only groups hold: every Int is interpreted, and the byte shape admits only plain `char` (0075 item 12). The completion point is clean (`encode.cpp:44671-44679`).
2. **No soundness content; settled: no fact is needed.** I agree. One guard: reading `lo`/`hi` of an `is_fn` type is an internal error, never a default 0..0.
3. **Sound; not sufficient.** The separation row only maps an error; an infeasible `requires` cannot be established by a caller. Missing: finding 10. Run S62 (c) in Step 0.
4. **Findings 6 to 12.** Owners, audits and time boxes are otherwise named; 7 (9) is one short.
5. **Findings 7 to 9.** The questions rule, the box rules and the fork rules agree with handoff §4. `plan.md:479-480` and `orchestrator.md:127-129` still name the question dialog, which handoff §4 forbids; the cleanup should fix them.

## Checked

- **Read:** the draft; `plan.md` (M4 and the Session protocol); handoff §1 to §4 and §8; the questions rule; records 0011 (5, 6, 9), 0013 (4, 5), 0041 (3, 12), 0069 (4, 5), 0070 (1 to 8), 0007 (4, 6), 0075 (12); the `encode.cpp`, `vir.cpp` and `watchdog.sh` sites cited; both VeriFast sources; session 10's worktree status.
- **Unverified, from the brief:** the surveys, the fork's state, the lint's `enum_` rules, and `lower.cpp`.

## Needs

Nothing blocks this read. The record needs the owner's answers on findings 1, 3 and 11.

Files: `/home/mborland/.claude/plans/using-the-planning-and-temporal-hellman-of-a58cff5b-d4fa-4c5d-8673-a686d864a343.md`, `/home/mborland/Documents/cerastes/cerastes/src/backend/encode.cpp`, `/home/mborland/Documents/cerastes/cerastes/internal/decisions/0041-globals-and-static-locals.md`, `/home/mborland/Documents/cerastes/cerastes/internal/status.md`.

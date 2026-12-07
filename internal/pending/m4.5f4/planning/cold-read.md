# M4.5f4 planning: the cold read of the plan's draft (2026-12-07)

Verbatim report of a fresh agent (Plan type, Opus, no advisor) that read the plan's first draft, the handoff, the
record items the plan names and excerpts of the three surveys, and attacked it. What the plan did with each item:
**B1 taken** (item 13 and Part T key the harness and the mutation tool too; S58 (e)(ii) runs the VIR self-test).
**S1, S2, S3, S5, S6, S7, S9, S10 taken** as written. **S4 and S8, and C1's first three items**, proposed
narrowings for want of a consumer (no fold on demand at a loop's entry and back edge; the relaxed loop rule for list
loops only; a `return` as a trigger): the planner put the first two to the owner (question 561: "Build both as first
approved"), so both are built, with the loop trigger S4 names (a loop whose invariants hold a list instance counts
as holding a `fold`); the `return` trigger is dropped; S8's finding that the lowering builds no place for a site on
a formal is the plan's item 11. **C1's rest:** item 6 lost its `switch` and `&v->m` triggers (listed limits); the
pair rows among list instances stay (record 0070's rows as built). **N1 to N6 taken.** After the cold read the
advisor added: the call trigger lands in the same step as the fold it guards (Part A, A3); a form that Part B or C
builds gets no pin before its part; item 11 names `settle_predicate_loops`; an ordinary loop over the header only.

---

**Cold read of the M4.5f4 plan: one blocking item (the harness and mutation runs miss Part T's Silicon option), no soundness blocker, ten should-fix items**

## Blocking

**B1. Part T sets `--exhaleMode=2` in the driver only. The harness and the mutation tool keep running Silicon without it, so the full check goes red or the evidence is gathered in the wrong mode.** (Lines read.)
- Silicon is also started by `scripts/run_tests.py:2497-2503` (`silicon_command`). That function runs every `tests/viper-smoke/**/*.vpr` and every VIR self-test lowering case (`src/viper/selftest.cpp:7-11`, `scripts/check.sh:112-121`).
- `scripts/viper_mutate.py:398-402` starts it too, with the same fixed options. `run_tests.py:2493-2494` states the invariant: the harness and the driver pass the same options, so no outcome depends on which one ran.
- As written, three things break:
  - S58's (d) and (e) fixtures are filed as `tests/viper-smoke/memory/s58_*.vpr`. Those that verify only under mode 2 (the unknown-alias `unfold`, `n = c ? a : b`) fail in the full check.
  - New list self-test cases with an unknown alias fail the same way.
  - `viper_mutate.py` judges Parts A to C's must-fail tests in greedy mode, while the tool runs in mode 2.
- Changing the harness instead may change the pinned reports of `pl_two_chunks_*` (`selftest_cases52.inc:604-627`, `fail_only` counts fixed under greedy mode). That would be an unlisted Flip.
- **Fix:** Commit T also keys `silicon_command` and `viper_mutate.run_silicon` on "the `.vpr` declares a `predicate`". Add `test_run_tests.py` cases (line 270 asserts `cmd[:8]`). Put the self-test's predicate cases into S58 (e)(ii), and list any changed self-test expectation as a Flip, otherwise stop and ask.

**No soundness blocker found.** What I checked:
- Vacuity of the unit beside its site: the two liveness cells at `write` force distinct blocks.
- The `x == null` exemption: `P(null)` holds nothing. A second unit over a non-null pointer is refuted by its liveness cell.
- The inserted `unfold`'s guard: skipping it only makes the dereference's own row fail.
- The implied measure, read in silver's `NestedPredicates.scala`:
  - An `unfold` of `P(null)` inhales nothing (an `Implies` becomes an `If`).
  - A freshly folded instance gets no nesting fact, so a loop that rebuilds its head fails `termination`.
  - Reversing a list passes.
- Cycles: the value rule accepts `n->next = n`, but the one-node fold on demand cannot fold it, and written folds cannot fold a cycle.
- Stores, `free` and `memset`/`memcpy` that drop a list all leave a `P` chunk, which the end or back-edge `forperm` row reports.
- Item 11's frame: Viper's loop frame keeps the body off `s`'s block. `predicate_loop_ok` already refuses any non-holder pointer variable, parameter copies included (E:26490-26503).
- The routes item 3 names: owning locals, parameters, results and globals, named objects, static and by-value structures, `must_init` and `ref_to_uninit`. Also arrays (M4.8 already refuses them), unions, `reads`/`live` (close nothing) and allocation views (close nothing; P(null) is made at hand-over).

## Should fix

**S1. The checker's `instance_rules` and the marker rule are assigned to no step.** (Read; the gap is inferred.)
- `check.cpp:1959-1968` refuses any atom or block atom beside an instance.
- `check.cpp:1969-1982` refuses a marked or `restrict` parameter or result in such a contract.
- A1 covers only trap 3 (`:1992`). A2 and A3 name no `check.cpp` site for item 4.
- On the reader side, `contract_has_marker` is checked only in `predicate_use` (E:9543-9547). `apply_owning_closure` runs after the "beside" check (E:8109-8148). So `struct stack *restrict s` (or `must_init`, `not_invalidating`) with `requires(owns_block(s))` reaches the checker as exit 3, not a pinned rejection.
- **Fix:** item 4 states 0069 item 4's marker/`restrict` rule for list-instance contracts at the reader (M8). A3 amends `instance_rules`.

**S2. The separation row's text and its formula disagree.** Item 4 says "against each block site of the list", but the formula is `block_of(a) != block_of(root)`.
- A fold on demand can fold another site's block. Example: `ensures(owns_block(a) && owns_block(b))` over nodes with `a->next == b`.
- The source sites' rows run first and pass. Then the fold consumes `b`, and only Silicon's exhale fails (internal).
- **Fix:** one row per list instance against every block site in its clause list: other parameters' sites and other closure clauses, not only the root.

**S3. A3 places item 8 in `instance_rows`, but at a call that function cannot run a fold.**
- At a call, `instance_rows` only asserts: it reaches the code through `obl(full, …)` (L:9883-9887), and `Full` holds obligations and effects (L:809-823). A fold changes state.
- **Fix:** say where the call-site fold stands. For example, a statement before the call: calls stand alone and their arguments are variables or constants. State the resulting row order and confirm it in S58 (a).

**S4. "No fold on demand ever runs in an ordinary loop" (item 8) is false for nested loops.**
- An inner predicate loop's entry fold runs inside an ordinary outer loop whenever the inner body has no `unfold` or call. `stmt_holds_fold` walks only Fold/Unfold statements (V:2440-2465), so the outer loop stays ordinary.
- The outer loop's predicate back-edge rows exist only under `loop_may_allocate` (L:26831-26845, 28061-28085).
- I believe the outer loop's heap-place rows catch the folded token (fail closed), but the plan rests on the stated claim.
- **Fix:** count "a loop whose invariant holds a list instance" in `stmt_holds_fold`, or drop the loop-entry and back-edge fold (see C1).

**S5. The lint recognises predicates only by their name pattern.**
- Every G rule matches `PRED_ID = P_[A-Za-z0-9_]+__[0-9]+` (`lint_viper.py:4912-4953`). Item 2 gives the list predicate "a prefix of its own", and item 14 lists only the new shapes.
- Shared shapes would hit default deny: item 5's unit in a contract, the invariant unit, written `fold`/`unfold` rows, `forperm` rows.
- The as-built leak-row presence rule requires one `perm(P(a)) <= write` row per nullable `ensures` instance, which item 12 removes for lists.
- **Fix:** item 14 says every 0069/0070 G rule reads the list prefix, and the presence rule expects no `<= write` row for it.

**S6. S58 (e)(ii)'s test selection misses 26 tests that declare a predicate and reach Silicon.** These are the VeriFast ports' twins in `tests/memory/negative/`: `cell_*` (7), `stack_*` (7), `sum_*` (9), `popn_*` (3), counted by grep.
- **Fix:** select by content (a predicate in the source and an `expect:` that reaches Silicon), plus the self-test cases (B1).

**S7. The written measure contradicts two records the Amends line does not name.**
- `CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))` is an atom in a loop measure.
- 0038 item 10 refuses that, lifted by "—" (`0038:191-201`; pin `reject_atom_in_loop_measure.c`).
- 0054 refuses a block site in a measure (`0054:154, 440`; pin `reject_owns_block_measure.c`).
- Item 5 also changes the meaning of a written guarded block site (0047 item 4, 0054 item 4) for list nodes.
- **Fix:** add them to the Amends line. Both pins stay.

**S8. Item 11 contradicts itself, and the consumer needs neither half of the change.**
- "With their closure clauses" conflicts with "a site through a load … stays refused": a closure clause is a site through a load.
- For `stack_dispose`, `atom_params` is empty. `held_keys` skips block sites on formals (L:23003-23012), the unused parameter copy becomes a holder (L:23496-23508), and `P(s->head)` is an instance.
- **Fix (consumer rule):** keep refusing a `requires` whose closure holds a non-list block site, and drop Part C's "five `atom_params` sites".

**S9. "A loop that keeps a list (M4.5f3)" is listed as "rejected at its C line", but no rule refuses it.** The loop meets the back-edge token row and reports `leak`.
- **Fix:** list it as a pinned false alarm, or add a refusal.

**S10. Part A has no split point between Commit 1a and Commit 1.** That span holds A2, A3, about 50 tests, the lint, and 150 minutes of audits, in about 3.5 hours.
- **Fix:** add a split (for example, items 1 to 5 committed behind the field's refusal), or say that an unfinished Part A is committed that way.

## The consumer, walked (B)

I wrote `create_stack`, `stack_push`, `stack_pop`, `stack_dispose` (with its loop), `nodes_dispose` and `main` from §1's contracts. Given the plan's own changes, every statement passes. Each row and rule below holds:
- **Liveness use rows (0028).** `n->next = s->head`, `next = n->next` and `free(n)` find their cells in the requires unit or in the nested unit after the `unfold`.
- **Calls stand alone.** Every call in `main` is alone with variable or constant arguments.
- **Plain-mode flags at returns.** Each return has every cell written.
- **Hand-over.** `stack_push`'s fold on demand finds `P(old head)`. `stack_pop`'s return needs no fold.
- **Separation.** It follows from the two liveness cells.
- **The dispose loop.** The entry row holds (`n == s->head`). R1 and R2 pass: no address-taken local, no owner, no global. The measure gets the nesting fact from its `unfold`.

The first rules that would refuse today, each needing its listed change:
- E:26464-26471, E:26583-26592 and C:7748-7755 (Part C);
- C:1959-1968 (not assigned to any step; S1);
- L:9850-9853, L:9907-9916 and L:21485-21501 (A3).

## Consumer rule (C)

**C1. Built with no consumer:**
- The fold on demand at a loop's entry and back edge. Every dispose loop already holds `P(n)` at entry and `P(next)` at the back edge, and this form is what creates S4.
- "A `return` counts as a fold". A return leaves the loop, so it never reaches a back edge.
- Item 11 for user predicates and for non-list closure clauses (S8).
- Two list leaves in one structure (pair rows).
- Item 6's `switch` and `&v->m` triggers. These are cheap, so they are minor.

**C2. Needed but not assigned:** `instance_rules` (S1) and the harness option (B1).

## Notes

- **N1.** Before Parts B and C, Part A's `main` cannot release a non-empty list. It reports `leak` unless it ends in a noreturn call; say so in Part A's test list.
- **N2.** `owning_field_cycle_pair` (`selftest_cases23.inc:200`) expects "makes the struct own itself". F2's rewrite of `check.cpp:514-532` must keep that text, or the case becomes a Flip. F2 should also name `encode.cpp:34697-34698` (the self-cycle message), not only `:34699`.
- **N3.** Item 12's `x == s->head` reads the heap at `l_end`. A twin that frees `s` gets an extra well-definedness error there. Snapshot the leaf at the return.
- **N4.** `close_source` returns at a merged written clause (E:7476-7494). A written `s->buf == NULL || owns_block(s->buf)` beside `owns_block(s)` drops `P(s->head)`. This fails closed (the caller's leak row catches it), but A2's probe should include a list leaf. The 0055 merge of a written clause on a list leaf needs its own refusal message.
- **N5.** Invariant 2 for the separation row: in C, a leaf in its own site's block fails first at the fold's leaf-permission rows, so the must-fail evidence is only S58 (c) plus `viper_mutate.py`.
- **N6.** S58 (e)(ii) runs Part T's driver change at Step 0, before record 0071 is filed. State that it is a spike under `build/`.

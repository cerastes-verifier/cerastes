# M4.5f2 planning: the cold read of the plan's draft (2026-12-06)

A read-only review by a fresh Plan agent (Opus) of the planning session of M4.5f2, saved verbatim (the agent's final
report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run. Nothing was built or
run. **Where this report and the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) differ, the plan is later.**
It cites the DRAFT's items and lines. Every blocking and should-fix item was taken into the plan before approval: B1
(lifted pins are retired and replaced, with `native-ok` and twins), B2 (items 9 and 10 reconciled: an old value needs a
`requires` instance, checked by the reader), S1 (pair rows in item 10), S2 (no other carrier of heap memory in a
predicate loop), S3 (value clauses lowered with C's conversions), S4 (the runs), S5 (§1's homes), S6 (the measure's
four sites), S7 (item 11's trigger), S8 (four sessions), S9 (the reading list's sizes); of the notes: `(void)head;` in
the port, `popn.c` holds `sum.c`'s functions, the category count on two pages, the direct form refused over a nullable
predicate, `unfold` of a null constant not built, the amended records' list.

---

I found two blocking items, both in the plan's flips and rule text. I found no rule in §2 under which a wrong program verifies.

## Blocking

**B1. F1 expects `verified`, but both F1 files will report a `leak` (B: the run is red, or "stop and ask").** [read]
- Both `tests/memory/negative/pred_reject_pointer_member_block.c` and `doc/modules/ROOT/examples/memory/predicate_list_node_rejected.c:16-20` contain `void use(struct node *n) CERASTES_REQUIRES(node(n)) { (void)n; }`.
- The function ends still holding `node(n)`, and it has no `ensures`. Record 0069 item 7's row then fires: `predicate_leak_rows` stands at every function end, with exemption `false` (`src/vir/lower.cpp:21132-21177`). `tests/memory/negative/pred_leak_dispose_missing.c:1,18-21` is the same shape and expects `error leak @` the closing brace.
- F1 and F3 also move files into `tests/memory/` as positive tests. Each one then needs a `// expect: native-ok` line (`scripts/run_tests.py:376-395`) and an `error` twin (`ERROR_TWIN_AREAS`, `scripts/run_tests.py:409-412, 884-890`). `run_tests.py --check-headers` (`scripts/check.sh:67`) enforces both, and F1/F3 mention neither.
- **Fix:** in F1, pre-approve a body edit (for example `CERASTES_ENSURES(node(n))`), or expect `error leak @ L<brace>`. Add to F1 and F3 that each moved file gains `native-ok` and a new `error` twin.

**B2. Item 9 contradicts item 10 and §1's M8 list, and F3 depends on which one wins (C).** [read]
- F3 keeps `pred_get_reject_old_value_forms.c:45` accepted: `CERASTES_INVARIANT(0 <= i && i <= n && cerastes_old_value(cell_value(c)) == …)`. That invariant holds no instance.
- Item 9 admits it.
- Item 10 says "a getter application in an invariant is over an instance of the same invariant written before it". §1 refuses "a getter application … in an invariant that does not hold its instance". An implementer following either of those refuses L45. Its retired `expect:` line then leaves an unexpected rejection, and the session stops.
- Item 9 also does not say where the framing row of an old value in an invariant stands. `f__wf` never lowers invariants. With no `requires` instance, the guard G is false and the value silently becomes `old(d)` (`lower.cpp` `old_value_node` today errors outside Method/Ret/Wf).
- **Fix:** one sentence in item 10 exempting applications under `cerastes_old_value`. Also state that the framing row is `assert G` at the loop's entry, or refuse an old value when G is false.

**A (soundness): no blocking item.**
- [inferred] Loop invariants cannot create vacuity: Silicon exhales the invariant at entry, so an infeasible invariant fails there.
- [inferred] Contract vacuity is closed by the guarded liveness line plus the strict `a != b` rows.
- [inferred] The `pg_…__wf` assumptions are theorems by induction on the least fixed point. If a value clause is unsatisfiable together with fact (i), no non-null instance can be folded, so a vacuous `__wf` covers no reachable state.
- [read] Termination:
  - The plugin auto-imports `predicate_instance.vpr` (`TerminationPlugin.scala:182`).
  - It adds the nested relation through `Implies`/`CondExp` bodies (`NestedPredicates.scala`).
  - The loop check is `old_cond && w.cond ==> decreasing`, placed after the body, so the back-edge framing rows come first (`MethodCheck.scala:180-229`).
  - The caller's measure is read under `Old` at recursive calls (`MethodCheck.scala:81-82`).
- [read] Silicon's recursive-unfolding arm is not reached: the cycle counter is decremented before the `in` clause is evaluated (`Evaluator.scala:697-766`).

## Should fix

**S1. Item 10 has no pair row.** [read]
- Item 10 writes held, non-null and liveness rows per instance, but no `a != b` row per pair (`instance_rows`, `lower.cpp:9592-9603`, has one for contracts).
- For `nodes(a) && nodes(b)` with `a == b`, both per-instance rows pass on one chunk. Silicon's own invariant exhale then fails as `internal`, against 0028 item 11 and 0038 item 4.
- **Fix:** add strict pair rows, and add "two null instances" to M8.

**S2. Item 11's second bullet overclaims.** [inferred]
- The claim: the remaining places are never cells of an instance-held block.
- Two kinds of carrier are not 0047 item 10 heap places and can still hold the liveness cell or token of a block that an instance holds:
  - automatic parameter places: `kl` for a `live`/`owns` atom (0038 item 3; `lower.cpp:23145` skips those copies);
  - loop owners: `owner_invariants`, `lower.cpp:28715-28800`, holds `acc(tok)`, the cells and `lv`. As built item 7 lets an unmarked alias fold an owning local's block.
- When the unit and one of these carriers both claim the cell, the result is `invariant.not.established`, i.e. exit 3 on a possibly correct program.
- **Fix:** refuse such a carrier beside a predicate loop (M8), or give it a `check.cpp` backstop with a pin.

**S3. Value-clause conversions.** "No conversion that can fail" is always true of the usual arithmetic conversions. The real risk is a value-changing one: `u < -1` on an `unsigned` getter means `u < UINT_MAX` in C. State that clauses go through the ordinary contract lowering with C's conversions. [inferred]

**S4. §7 misses cheap runs.**
- Rule h is source-only; `--html` does not run it (`check_doc_examples.py:107-118`). Commit 2 needs `check_doc_examples.py` without `--html`.
- `run_tests.py --check-headers` (catches B1's header and twin problems) and `format.sh --check` should run before each commit.
- `test_lint_viper.py` should run before Commit R, which edits `lint_viper.py:5019` and `test_lint_viper.py:22750`. [read]

**S5. F4's home list is incomplete.** These forms name M4.5f2 today, stay refused, and §1 places none of them: [read]
- `pred_reject_predicate_forms.c` L87, L92, L97 (pointer-to-pointer parameter; block atom off the parameter);
- `pred_get_reject_loaded_read.c` and `pred_get_reject_other_pointer_parameter.c`;
- `pred_get_reject_getter_conversion.c` and `pred_get_reject_getter_shapes.c`;
- `tests/scalar/negative/reject_pure_call_in_{function,loop}_decreases.c`.

List them in §1 rather than leaving each one to §8's deviation rule.

**S6. The getter's measure is refused today in four encoder places, not just the front end.** P88 (d) probes only the front end. Name the four sites for edg-backend: [read]
- `encode.cpp:8544` (`call_in_annotation`);
- `encode.cpp:8100` ("a measure that is not an integer");
- `encode.cpp:8104` (a `pure` measure that reads memory);
- `encode.cpp:10436ff` (`missing_decreases`).

**S7. Item 11's trigger is ambiguous on two points.**
- Does a `fold`/`unfold` in a nested loop make the outer loop a predicate loop?
- Does "used in the loop" include the invariant, the measure and assignments? (`collect_local_uses`)

**S8. Session 3 will not fit.** [read]
- M4.5f1's Commit 2 (`302540e9`, 126 files, about 10.8k lines) plus the `cell.c` port took a whole session.
- Part D alone is of that size, and E and F come on top.
- Plan four sessions, matching 553's "likely 4", with Part F in session 4 by default.

**S9. Start-up reading.** [read]
- Measured: plan 39.1 KB; 0069 items 3-8 and 10, 9.2 KB; 0062 items, 12.3 KB; 0038 item 3, 5.2 KB; 0047 item 10, 4.9 KB; handoff 14.7 KB today. That is about 85 KB before `code.md` §2 and `loops.md`'s decisions.
- M4.5f1 session 2 planned 104 KB and read 172 KB.
- State the two survey sections' sizes.

## Notes

- **Appendix A verifies on paper under §2** [inferred]:
  - `push`'s fold row follows from the `requires` through `pg_stack_count`'s axiom.
  - `pop` gets `head != null` from `0 < count` (S57 (c)).
  - `popn` gets `0 < stack_count(s)` from the kept path condition `n <= pg(snap0, s)` plus `old`.
  - The dispose loop's measure is framed by the invariant at the top of each iteration and by the back-edge row at the end.
  - In `nodes_get_sum`, `result += n->value` stays within ±INT_MAX·(c+1) ≤ 2^62.
  - The `f__wf` products stay in range.
  - The calls stand alone, so 0021 item 4's explicit check is never printed.
  - `stack_pop(s);` inside the loop is an admitted expression statement.
  - The only snag is native: `head` is read only by `CERASTES_UNFOLD`/`CERASTES_FOLD`, which expand to nothing (`cerastes.h:80-81`), in `stack_is_empty` and in `stack.c`'s dispose. With `-Werror` that fails; P88 (f) covers it.
- VeriFast's `popn.c` also contains `stack_is_empty`, `nodes_get_sum` and `stack_get_sum`. Appendix A marks them "sum.c only", so the `popn.c` port must include them or list them under "Left out". [read]
- `error-messages.adoc:12` and `verifying.adoc:216` say "twenty-one" categories. With `fold` it becomes 22. [read]
- `fold` is already the harness's Viper category for `fold.failed` in `.vpr` tests (`run_tests.py:999`, `silicon_output.cpp:34`). The overlap is legal, but S57 twins will be confusing.
- Unlisted amendments: 0069 item 9 (the direct form gets the nullable guard, which also has no consumer), 0038 item 6, 0039 item 8.
- `lower.cpp:30964` is a comment, not a message text.
- `main` is `14841ffa`, two unpushed docs commits after `origin/main` = `1061ee9f`. "After approval" step 5's state line is therefore wrong, and `memory.adoc:2755` has moved to about 2751-2758. [read]
- `unfold` of a null constant has no consumer: the ports unfold `n`.
- 0062 item 10's cycle check records edges only from applications inside a `pure` context (`encode.cpp:9649`). Say explicitly that a getter's `requires` instance and a value clause are not edges of it.

### Critical Files for Implementation
- /home/mborland/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/mborland/Documents/cerastes/cerastes/src/backend/encode.cpp
- /home/mborland/Documents/cerastes/cerastes/src/vir/check.cpp
- /home/mborland/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/mborland/Documents/cerastes/cerastes/scripts/run_tests.py

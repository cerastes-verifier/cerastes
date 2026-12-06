# M4.5f2 planning survey: every test, doc example and source text that names M4.5f2, classified (2026-12-06)

A read-only survey by an Explore agent (Sonnet) of the planning session of M4.5f2, saved verbatim (the agent's final
report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run. Nothing was built or
run. **Where this report and the plan (`.claude/plans/m4-5f2-recursive-predicates.md`) differ, the plan is later.**
**Known differences (the plan's §1 Flips decide):** (1) `pred_get_reject_old_value_forms.c` L45 is LIFTED (the plan's
item 9: an old value in an invariant needs only the function's `requires` instance), not STAYS; (2) the two files this
report says "would verify" (`pred_reject_pointer_member_block.c`, the doc example `predicate_list_node_rejected.c`) do
NOT verify as they stand (their `use()` ends holding its instance: a `leak`), so every lifted pin is retired and
replaced by new tests, never re-expected in place; (3) the staying forms' homes are the plan's §1 list (M8, M4.5f3 for
a predicate's further parameters, M4.5f4 for the two owning-field pins), not "M8" throughout; (4) the brief's B6 said
a null constant for `fold` and `unfold`: the plan admits it for `fold` only; (5) this report searched for the string
"M4.5f2", so the VIR self-test and lint self-test cases behind the lifted rules are not in it (the plan's F5).

---

The classification below covers all 45 hits. I changed nothing and ran nothing. Of the 40 test and doc files, 34 are tests and 2 are doc examples that pin M4.5f2 behaviour. The other 3 are test files that only mention M4.5f2 in a comment. `scripts/` and `src/` account for the other 5 hits (`scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `src/backend/encode.cpp`, `src/vir/lower.cpp`, `src/vir/check.cpp`), listed after the tables. No file under `include/` matches.

Three entries are doubtful, and I classed all three STAYS. They are flagged "DOUBTFUL" in the tables.

## tests/scalar/negative

Every file here STAYS. The text to change is the `Pins:` home, which becomes M8.

| file | expect line | pinned construct | verdict | note |
|---|---|---|---|---|
| reject_pure_contract_cycle.c | `rejected cerastes-unsupported_annotation @ L12` | `ENSURES(r, r <= f(n))`, a pure function reaching itself through its own `ensures` | STAYS | Named in the "stays" list. |
| reject_pure_mutual_recursion.c | `... @ L11`, `... @ L18` | `is_even` and `is_odd` calling each other | STAYS | Mutual recursion. |
| reject_pure_call_in_function_decreases.c | `... @ L15` | `CERASTES_DECREASES(ms(n))` | STAYS | `ms` is a pure function with no instance, so it is not a getter (B12 needs one). |
| reject_pure_call_in_loop_decreases.c | `... @ L18` | `CERASTES_DECREASES(ms(3 - i))` | STAYS | Same: `ms` is not a getter. |

## tests/memory and tests/memory/negative and tests/memory/verifast

| file | expect line | pinned construct | verdict | note |
|---|---|---|---|---|
| negative/pred_reject_pointer_member_block.c | `rejected cerastes-predicate @ L14` | `return cerastes_owns_block(n);` on `struct node { int v; struct node *next; }` | LIFTED | B2. The file has no null guard and no nested instance, so it would now verify. It could become a positive test. |
| negative/pred_reject_fold_in_loop_function.c | `rejected cerastes-unsupported_statement @ L22` | L22 `CERASTES_UNFOLD(cell(c));`, then a loop, then a fold | LIFTED | B6, a fold or unfold in a function that holds a loop. The loop invariant is `0 <= i && i <= n`, with no instance. It should verify. The risk is a loop-framing false alarm, since the M4.5e2 session-5 note pins one for pointer locals. |
| negative/pred_reject_instance_in_invariant.c | `rejected cerastes-call_in_annotation @ L23` | L23 `CERASTES_INVARIANT(cell(c) && 0 <= i && i <= n)` | LIFTED | B10. `c` is an unmarked parameter whose address is not taken. It should verify. |
| negative/pred_get_reject_getter_ensures.c | `rejected cerastes-unsupported_annotation @ L26` | L26 `CERASTES_ENSURES(r, r <= 100)` on a getter | LIFTED | B8. The body returns `c->x`, which nothing bounds. The likely new outcome is a verification error at the `ensures` (postcondition not proved), not "verified". |
| negative/pred_reject_body_recursive.c | `rejected cerastes-predicate @ L15` | L17 `cerastes_owns_block(n) && (n->next == NULL \|\| list(n->next))` | STAYS (DOUBTFUL) | It is the list predicate, but the guard is `n->next == NULL` inside the `&&`. B1 only allows `return p == NULL \|\| ( ... );`. So this shape still fails unless M4.5f2 also accepts this ordering. The file's `Pins:` text calls it "the list of M4.5f2". The caller must decide; as written, it stays. |
| negative/pred_get_reject_application_positions.c | `... @ L30` | L30 `CERASTES_CHECK(cell_value(c) == cell_value(c))` | STAYS | A getter application in a `check`. |
| same | `... @ L38` | L38 `CERASTES_INVARIANT(0 <= i && i <= n && cell_value(c) == cell_value(c))` | STAYS (DOUBTFUL) | B11 says "an invariant that holds the instance". This invariant does not hold `cell(c)`; the instance is only in the function's `requires`. If M4.5f2 also lets a getter in an invariant whose instance comes from the `requires`, this line is LIFTED. |
| same | `... @ L51` | L51 `CERASTES_DECREASES(cell_value(c) * 0 + n - i)` | STAYS | The getter is buried in arithmetic, not the whole measure or a component. The instance is also not in the loop invariant. |
| negative/pred_get_reject_old_value_forms.c | `... @ L35` | `cell(c) && cerastes_old_value(cell_value(c)) == 0` in a `requires` | STAYS | `cerastes_old_value` in a `requires`. |
| same | `... @ L45` | L45 `CERASTES_INVARIANT(... && cerastes_old_value(cell_value(c)) == cerastes_old_value(cell_value(c)))` | STAYS (DOUBTFUL) | `c` is a never-assigned parameter and the `requires` holds `cell(c)`, but the invariant does not hold the instance. It is LIFTED if that is all B11 needs. |
| same | `... @ L53` | L53 `r == cerastes_old_value(n)` | STAYS | `cerastes_old_value` over a plain parameter, not a getter application. |
| same | `... @ L60` | L60 `cerastes_old_value(dbl(n))` | STAYS | Applies a non-getter `pure` function. |
| same | `... @ L67` | L67 `cerastes_old_value(cell_value(r))` | STAYS | `r` is the result, not a parameter. |
| negative/pred_get_reject_old_value_positions.c | `... @ L37`, `L46`, `L53`, `L60` | `cerastes_old_value(...)` in a `check`, in a `decreases`, in a `requires` of a `pure` function, and over `cell_plus(c, n + 1)` | STAYS | All four are in the stays list. |
| negative/pred_get_reject_getter_shapes.c | `... @ L21`, `... @ L29`, `... @ L35` | L21 `requires(cell(c) && cerastes_reads(*p))` | STAYS | An atom beside an instance; the body is also not the exact getter shape. |
| same | (L29, L35) | L29 `return cerastes_unfolding(cell(c), c->x) + 1;`; L35 `return c->x;` | STAYS | The body is not exactly one `unfolding` return, or it reads without unfolding. |
| negative/pred_get_reject_other_pointer_parameter.c | `... @ L33`, `rejected cerastes-pure_function @ L39` | L33 `unfolding(cell(c), *q)`; L39 `unfolding(box(c), c->x)` | STAYS | A read through a pointer that is no instance argument; an unfold of an instance the `requires` does not hold. |
| negative/pred_get_reject_getter_applies_getter.c | `... @ L28`, `... @ L32` | L28 `c->x + cell_value(c)`; L32 `requires(cell(c) && cell_value(c) > 0)` | STAYS | L28 applies the getter to `c` itself, with no nested instance, so it is not B7. L32 is a getter in a getter's `requires`. |
| negative/pred_get_reject_getter_value_applies_function.c | `... @ L27` | L27 `c->x + dbl(n)` | STAYS | A getter whose value applies a non-getter `pure` function. |
| negative/pred_get_reject_loaded_read.c | `rejected cerastes-unsupported_expression @ L23` | L23 `g_cell->x` | STAYS | A global pointer read. The older rule of decision 0041 item 12 fires first. |
| negative/pred_get_false_alarm_before_instance_requires.c | `error permission @ L25` | L25 `requires(cell_value(c) == cell_value(c) && cell(c))` | STAYS | A getter written before its instance. No B item changes this order rule. It is still a false alarm. The `Pins:` home should move to M8. |
| negative/pred_reject_body_value_clause.c | `rejected cerastes-predicate @ L13` | L15 `cerastes_owns_block(c) && c->x == 0` | STAYS | A value clause that reads a member. |
| negative/pred_reject_body_condition.c | `... @ L13` | L15 `c != NULL && cerastes_owns_block(c)` | STAYS | Not the exact null guard. |
| negative/pred_reject_two_parameters.c | `... @ L13` | `cell_with(struct cell *c, int v)` | STAYS | A value parameter. |
| negative/pred_reject_atom_beside_instance.c | `rejected cerastes-unsupported_annotation @ L19` | L19 `requires(cell(c) && cerastes_owns_block(c))` | STAYS | An atom beside an instance. |
| negative/reject_owning_field_mutual.c | `... @ L16` | `struct A`/`struct B` owning each other | STAYS | Recursive `owning`. |
| negative/reject_owning_field_recursive.c | `... @ L9` | `struct node *next CERASTES_OWNING;` | STAYS | Recursive `owning`. |
| negative/pred_reject_predicate_forms.c | L70, 72, 77, 82, 87, 92, 97, 103, 108 (`cerastes-predicate`), 108 (`cerastes-unsupported_attribute`) | no body, variadic, value parameter, `const`, pointer-to-pointer, `owns_block(c + 1)`, other body, no parameter, weak (two errors) | STAYS (all 10) | The M4.5f2 homes in the `Pins:` text are the value parameter, pointer-to-pointer, offset block and other body. They all move to M8. |
| negative/pred_reject_instance_forms.c | `... @ L72`, `L78`, `L85`, `call_in_annotation @ L92` | `cell(g)` over a global; `cell(c) && cell2(c)`; the same instance in two clauses; `CERASTES_DECREASES(cell(c))` | STAYS (all 4) | The L92 function is not a getter, so it is not B9's shape. |
| negative/pred_reject_fold_forms.c | `rejected cerastes-unsupported_statement @ L68`, `L79`, `L80`, `L86`, `L97` | `unfold(cell(c + 0))`; fold and unfold through a cast; unfold of an `owning` parameter; a fold of `c` after `&c` is taken | STAYS (all 5) | None is B6's null constant. |
| negative/pred_reject_call_more_forms.c | `rejected cerastes-unsupported_expression @ L71`, `L80`, `L81`, `L90`, `L99` | L71 `g = cell_get(c)` with `extern int g;` declared in the function; then a comma, `?:` and a `(void)` cast | STAYS (all 5) | Only L71 names M4.5f2. The others already name M8. |
| negative/pred_reject_call_assign_forms.c | `... @ L78`, `L79`, `L89`, `L99`, `L109`, `L116` | `y = cell_get(c)` nested in an expression, to a static local, to a global | STAYS (all 6) | |
| negative/pred_reject_call_stand_alone_forms.c | `... @ L73`, `L81`, `L87`, `L95`, `L105`, `L113`, `L121`, `L128`, `L137` | a call with a non-constant, non-variable argument; a call inside an expression | STAYS (all 9) | |
| negative/pred_reject_call_address_taken_argument.c | `... @ L51` | `cell_set(d, 1)` with `&d` taken | STAYS | |
| negative/pred_reject_call_in_expression.c | `... @ L48` | `1 + take(c)` | STAYS | |
| pred_loop_beside_instance.c | `expect: verified`, `expect: native-ok` | | NOT A PIN | `Pins:` and line 5 mention M4.5f2 only as a possible false-alarm outcome. The invariant has no instance, so the verdict is unchanged. |
| owning_field_chain.c | `expect: verified`, `expect: native-ok` | | NOT A PIN | Line 5: "pre-agreed cut 3 ... naming M4.5f2". |
| verifast/cell.c | `expect: verified`, `expect: native-ok` | | NOT A PIN | Line 7: "(question 548 ...; M4.5f2)". The port keeps its getter `cell_value`, so its expects are unaffected. |

## doc/modules/ROOT/examples

| file | expect line | pinned construct | verdict | note |
|---|---|---|---|---|
| memory/predicate_list_node_rejected.c | `rejected cerastes-predicate @ L12` | L14 `return cerastes_owns_block(n);` on a list node | LIFTED | B2. It would verify, so the example would be retired or made positive. Line 3 of the file and `memory.adoc` carry the "home: M4.5f2" prose. |
| annotations/predicate_in_range_rejected.c | `rejected cerastes-predicate @ L7` | `in_range(int lo, int hi, int v)` | STAYS | Value parameters. Line 3 ("home: M4.5f2") and `annotations.adoc` move to M8. |

## scripts, src, include

There are no `rc` self-test cases that name M4.5f2. A grep of `src/vir/*.inc`, `src/viper/*.inc` and the self-test sources finds none. `include/` has no hit.

- **`scripts/lint_viper.py:5019`**: the text is "a pointer member is no leaf of a predicate (M4.5f2)". It describes B2 for pointer-to-structure members, so the message changes. It stays for other pointer members.
- **`scripts/test_lint_viper.py:22750`**: it asserts that same string. It changes together with `lint_viper.py:5019`.
- **`src/vir/lower.cpp:30964`**: a comment saying "a `check`, a loop invariant and a measure are M4.5f2's". It is mixed. A loop invariant (B10, B11) and a measure (B12) are lifted. A `check` stays, so re-home it to M8.
- **`src/vir/check.cpp`**, by line:
  - **500**: the comment on recursive ownership. STAYS.
  - **1270**: several parameters. STAYS.
  - **1278**: a structure with a pointer member. B2 for pointer-to-structure members; the rest stays.
  - **1295**: "a value clause, a condition or another atom". Mixed. B1, B3 and B4 are lifted. A value clause that reads a member and any other condition stay.
  - **1401**: "a loop invariant or a `check`". Mixed. A loop invariant is B10, a `check` stays.
  - **1449**: a read through a loaded pointer. B7 for `p->m` as the application's argument; otherwise STAYS.
  - **1571, 1587**: a call that is not its own statement, and a non-constant argument. STAYS.
  - **1629**: a function that holds a loop. B6, lifted.
  - **1663, 1668**: an instance twice. STAYS (liveness).
  - **7086, 7092**: a getter in a `check`, a loop invariant or a `pure` function. Mixed. A loop invariant is B11, a `pure` function's contract in B7, a `check` stays.
  - **7338**: a place through a loaded pointer. STAYS.
  - **7412**: a `pure` function applying itself in its contract. STAYS.
  - **7447**: mutual recursion. STAYS.
- **`src/backend/encode.cpp`**, by group:
  - **Lifted or partly lifted (the message changes or disappears)**:
    - 7983: an `ensures` on a getter (B8; other clauses stay).
    - 8343: a pointer member (B2).
    - 8365, 8376, 8382, 8402: a body that is not exactly `return cerastes_owns_block(p);` (B1, B3, B4; a value clause or a condition stays).
    - 8397: a nested or recursive instance (B3; two nested instances stay).
    - 8420: an instance in a loop invariant (B10).
    - 8424: a predicate in a `decreases` (B9 for the getter shape; otherwise stays).
    - 9270: a read through a loaded pointer in a `pure` body (B7's `p->m`).
    - 9386: a function in a `decreases` (B12).
    - 9422: a getter applied by a getter (B7).
    - 9426: a `check` or a loop invariant (loop invariant B11; `check` stays).
    - 9793, 9852, 9895: the getter shape (B7).
    - 10266: `cerastes_old_value` in a `check`, loop invariant or `decreases` (the loop-invariant part is B11).
    - 24721: a fold argument that is not a pointer variable (B6's null constant; the rest stays).
    - 30062: a fold or unfold in a function that holds a loop (B6).
  - **Stays (re-home to M8)**:
    - 8049: an instance held twice.
    - 8065: an atom beside an instance in a getter's `requires`.
    - 8274: several parameters.
    - 8309: a value parameter.
    - 8319: a pointer to a pointer.
    - 8406: a block through a load or offset.
    - 8575, 24703: an argument count other than one.
    - 8598: a loaded pointer or offset.
    - 8695, 8705: a call position or argument.
    - 9377: a getter whose value applies a function.
    - 10258: `cerastes_old_value` in a `pure` function.
    - 10262: `cerastes_old_value` in a quantifier's function.
    - 10299, 10309, 10325: `cerastes_old_value` over something that is not a getter application.
    - 10366 (comment), 10419, 10436: a `pure` function reaching itself, and cycles.
    - 24711: a loaded pointer in a fold.
    - 32951, 32953: recursive ownership.

## Summary

1. LIFTED `// expect:` lines: 5 in 5 files. They are `pred_reject_pointer_member_block.c` L14, `pred_reject_fold_in_loop_function.c` L22, `pred_reject_instance_in_invariant.c` L23, `pred_get_reject_getter_ensures.c` L26, and the doc example `predicate_list_node_rejected.c` L12.
2. STAYS lines: 76 (75 in tests and 1 in the doc examples). Three of them are DOUBTFUL: `pred_reject_body_recursive.c` L15, `pred_get_reject_application_positions.c` L38, and `pred_get_reject_old_value_forms.c` L45.
3. NOT A PIN: 3 files, 6 expect lines (`pred_loop_beside_instance.c`, `owning_field_chain.c`, `verifast/cell.c`). Their expects are unchanged. Only comments mention M4.5f2.
4. Files that are wholly lifted: all 5 above. Each has a single expect line. Four become positive tests or are retired. `pred_get_reject_getter_ensures.c` more likely becomes a verification-error pin, because its body reads an unbounded `c->x`.
5. Files that mix LIFTED and STAYS: none by `// expect:` line. Four files mix lifted and staying forms inside the source: `pred_get_reject_application_positions.c`, `pred_get_reject_old_value_forms.c`, `pred_reject_body_recursive.c` and `pred_reject_call_more_forms.c`.
6. Files whose expects stay as written, so only the `Pins:` or message home text changes (M4.5f2 to M8): 30 files, with 76 lines. In `pred_reject_call_more_forms.c`, only the L71 `Pins:` clause names M4.5f2; its other four lines already say M8.
7. Check the 3 doubtful lines against the exact accept grammar before touching them. L38 and L45 both depend on whether B11 needs the instance in the invariant itself. L15 depends on whether B1 allows `n->next == NULL || list(...)` inside the `&&`.
8. The `rc` self-test cases that name M4.5f2: none.
9. Other places that carry M4.5f2 text and will need edits: `doc/modules/ROOT/pages/memory.adoc` and `annotations.adoc`, plus `internal/` notes, which I did not classify.
10. There is no `// expect:` outside the 5 LIFTED lines that B1 to B12 forces you to change. If you apply the three DOUBTFUL decisions in the opposite direction, up to 3 more lines move.

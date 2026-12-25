# edg-backend-1: Part Q in the encoder (record 0076 item 24), report 1

## Outcome
Table Q0 done; the move of `finish_predicates` (step 0) and the three forms are built in `src/backend/encode.cpp`, each as a patch of its own. Every probe of a wrong program was refused or failed.
No STOP met. All three proofs pass: no existing program's Viper or map changes; exactly the four approved pins flip; the other changed texts are the reworded clause-form message in four pins that stay rejected.
Not run: `run_tests.py`, the lints, the self-test's Silicon cases, `check.sh`, the new tests of the test-mutator (none of these are in my briefing).

## Table Q0 (probes `$S/edg-backend/q0/`, `--il_display`, both modes; reader `q0/tree.py`) [R]

| written form | IL node (C23; C++20 differs where said) |
|---|---|
| `p->cb == NULL`, `NULL == p->cb`, `== 0`, `== nullptr` | `eok_eq(eok_points_to_field(p, cb), K)`, either side; `K` a `ck_integer` of the member's pointer type, tree = generated `eok_cast` chain over `0` (C++ `nullptr`: over `std::nullptr_t`). C wraps the whole `return` in a generated `eok_bool_cast`, C++ does not |
| `== f`, `f ==`, `== &f`, `!= f` | `eok_eq`/`eok_ne` with a `ck_address`/`abk_routine` constant; its tree is `enk_routine f`, or `eok_address_of(f)` for `&f` |
| `static` f, declared-only f, f defined later | the same node |
| f through a contract type's plain spelling (`K *` member, `int (*)(int)` function) | constant of the plain type; the member's K comes from the member's declared type |
| `(K *)f` | tree = non-generated `eok_cast(f)` (`fn_source`: refused) |
| `!p->cb`, `!(p->cb != NULL)`, bare `p->cb`, `(*p).cb` | `eok_not` over the field (C++ over `eok_bool_cast`), `eok_not(eok_ne)`, the field itself (C++ `eok_bool_cast`), `eok_dot_field(eok_indirect)`: none is normalized to a comparison |
| wrong signature | a front-end error (`#42`) in both modes |
| getter `unfolding(P(p), p->cb)` | `eok_comma(call cerastes_unfolding_(P(p)), eok_points_to_field)` |
| `p == NULL ? NULL : p->cb` | the comma's value `eok_question(eq(p, 0), 0 of K *, field)` |
| `p->cb == inc ? 1 : 0` | `eok_question(eok_eq(field, inc), ...)` |
| `bool` results | C `bool` getter returning a comparison: `eok_bool_cast(comma)` (already refused as a converted `bool` getter); C++: `eok_comma(.., eok_ne/eok_eq)`; an `int` getter in C++ has a generated `eok_cast` around the comparison |
| `cerastes_old_value(g(p))` | `eok_indirect(eok_cast(call cerastes_old_value_(cast(g(p)))))` |

Readers of a specification function's body and when they run [R, by reading `Encoder::run`]:
1. the routine loop: `read_pure` of every `pure` function with a `requires`, `ensures` or `decreases` (getters included), and the contracts of functions (`function_of`), which shape predicates on demand;
2. the `encode_body` loop: instances in code and callee contracts, `check`s, invariants;
3. `check_unused_contract_types`, then the pending type contracts in `complete_fn_types`;
4. `finish_predicates`: step 2 of predicates only step 1 met (nested ones), step 3 (value clauses, their getters);
5. `reject_mentions_in_spec_bodies` (a scan, no reader).
`finish_predicates` needs nothing that `complete_fn_types` or `add_static_local_atoms` makes (the byte-identity proof below is the evidence; no reader of expressions runs after it).

## Patches (apply in this order onto ddb338ea; il-analyst's q0, q1, q2, q3 in between)
`$S/part-q0b.patch` (the move), `part-q1b.patch` (i), `part-q2b.patch` (ii), `part-q3b.patch` (iii). `q0 q0b q1 q1b q2 q2b q3 q3b` applied to `$S/q0-wt` reproduced W's `src/` files byte for byte [R, `cmp`].
Also appended (not in the patches): a section in `internal/encoding.md` and one in `internal/il-inventory.md`.

- **q0b**: `finish_predicates()` moved into `complete_fn_types`, after the pending-type-contract loop, before `check_implementer_strings()`.
- **q1b**: `== NULL` in `read_member_clause` (`op`), the message of accepted forms, `prog_.seal_fn_types()` after the moved call.
- **q2b**: `== f` / `!= f`: `convert_member_designators` after the predicate's step 2, under a clean `Ctx`, through `fn_read_source`/`fn_designator`; the scan's exemption by expression node (`exempt_compared_name`, `mention_exempt_`).
- **q3b**: `callback_getter` (result read by `fn_signature_type`); `getter_callbacks` (positive walk of the IL of every unfolding value, the direct form included); `getter_names_` (the only names a `pure` function reads); the K getter's `ensures` (`callback_ensures_ok`); the positions of a K application (`compared_application`, `Ctx::fn_apps`, `callback_application_ok`); no K getter in a value clause.

## Proofs (frozen binaries `$S/frozen/{q0,q1,q2,q3}`, checkout `$S/q0-wt` = ddb338ea's tests; against `$S/base/`) [R, `tools/proof.sh`, `cmpvpr.py`, `cmptexts.py`]
- **q0 (the move):** Viper and maps identical (32166 files; only `MANIFEST` run id and `.regen.lock`), self-test cases, rejection list and raw texts (6088) identical.
- **q1:** Viper and maps identical; rejection list: only `fnptr_pred_reject_clause_equal_null.c` flips (pin of (i)); texts: the flip, and the reworded clause-form message in `..._bare`, `_designator`, `_equal_designator`, `_not`, `_star`, `_two_members` (their `expect:` lines are category and line only). Self-test: no old file differs.
- **q2:** Viper and maps identical; rejection list: only `fnptr_pred_reject_clause_designator.c` and `_equal_designator.c` flip (pins of (ii)); texts: the message again in `_bare`, `_not`, `_star`, `_two_members` and the two flips. Self-test: no file differs from q1.
- **q3:** see "q3 proof" at the end.

## Wrong programs tried (all refused or failing; `$S/edg-backend/p2`, `p4`) [R]
fold `== inc` over `dec`; fold `== f` and `!= f` over an unknown pointer; `!= f` over `f`; `== f` over another function; a call through a `== f` member knows K's contract only (`r == 0` fails); `f` not satisfying K, the predicate met only as a nested instance (late read); the same for a predicate first met through a value clause; a getter of the nested instance naming such an `f` in a value clause;
recursion through a `== f` clause (`function_pointer_recursion`); a `static` local of an `f` converted only in a clause, `check` after a call of a declared-only function (fails; verifies with `== NULL` instead: the differential); `get(h) == zero` over a cell holding `one`; getter `ensures != NULL` over a predicate without the clause; `old_value` of a changed cell (body and loop); `get(a) == get(b)` unrelated; K/K2 of one signature (getter over member, two getters); `get(h) != NULL` through a predicate without the clause;
declared-only `f` without a contract (refused), with a contract too weak (`function-type`).
Predicate and getter in a user's header: the same results. `f`'s own contract applying the getter that names `f`: read with the getter's signature and `requires` (which stand before its body), and judged by the dispatcher.

## Decisions for the orchestrator / points for the auditor
1. **"Read right" for a getter applied in `f`'s contract while it names `f`** (item 24 allows refused or right): read; the application uses only the getter's signature and `requires`. A `decreases get(h)` of that shape in a non-recursive function is not judged by anything (no measure is needed there).
2. **A K getter's `ensures` is exactly zero or one clause**, and that one the null comparison (a second clause, also one over a parameter only, is refused). Narrower than a reader might expect from "may be one comparison of the result with a null pointer constant".
3. **Ghost values and lemma values:** `check(g(p) == f)` statements are allowed; ghost initializers/assignments and lemma arguments are refused (the record names four positions).
4. **The reworded clause-form message** changes the raw text of four pins that do not flip (listed above).
5. A null constant in a member clause prints as `NULL` in the `fold` row's text whatever was written (`== nullptr` too), as `!=` did before.
6. In C++ `zero == one` inside a getter's value is refused with the "a function's name or a null pointer where no function pointer type is expected" text (C: the getter's own text); both refuse.
7. **A defect of my own, found by the q3 proof (and by il-analyst) and fixed:** the first q3b walk took the sequence macros' nodes for function pointers (they are typed `cerastes_seq_any_`, a `void (*)(void)`), so 202 (file, mode) pairs of existing programs were refused. `is_seq_machinery` excludes exactly a call of `cerastes_seq_new_`/`cerastes_seq_op_` of the header and the cast of a sequence to `cerastes_seq_any_`; their operands are still walked. The auditor should read `is_callback_node`/`is_seq_machinery` with that in mind: `il_fn_depth` alone is not "a K value".
8. The orchestrator's addition (an application compared with the function's own result, `ensures(r, r == get(h))`) verifies (`p4/ok.c`, `take`), and fails where the two differ (`p4/f4.c`).
9. **A limit found by probing (fail closed, not fixed): a function's name compared inside an argument of `cerastes_seq_concat`, `_take`, `_drop` or `_at`, in a getter's value, is refused** by the scan of item 8 (`a call to "inc" is not allowed in an annotation`). These macros write the argument a second time under `__typeof__`; that copy is in the memory region and not in the statement tree, and the advisor's condition exempts only what the tree walk reaches. `cerastes_seq_of(int, h->cb == inc ? 1 : 0, ...)` alone is read and verifies (`p4/sq4.c`). I recommend leaving it (M8) and pinning it, or exempting the region walk's copy too if the auditor finds that sound.

## q3 proof [R] (frozen/q3 built 00:13Z with il-analyst's final part-q3 and the final part-q3b; `$S/q3/`)
- Regeneration: **16082 of 16082 files written, 0 missing; Viper and maps identical to base** (only `MANIFEST` run id and `.regen.lock`).
- Rejection list against q2: the one change is `fnptr_pred_reject_getter_reads_callback.c` (c23, c++20) from three rejections to verified, the fourth approved pin. Against base exactly the four pins flip: `..._clause_equal_null`, `_clause_equal_designator`, `_clause_designator`, `_getter_reads_callback`.
- Raw refusal texts against q2: 2 differ, both of that pin. Self-test cases: no file differs from q2's.
- Probes on the same binary: `p4/ok.c`, `ok.cpp` verified (10 functions).

## Left behind
No process of mine runs. `$S/q0-wt` (a detached worktree with its own build, made by `tools/devwt.sh`, holding ddb338ea + the eight patches) and `$S/frozen/{q0,q1,q2,q3}` remain for the audits; remove them at the session's cleanup (`git worktree remove --force`). I have passed about 300k tokens: further work is better given to a fresh agent from `$S/edg-backend-state.md`.

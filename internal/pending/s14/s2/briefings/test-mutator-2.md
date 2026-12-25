# test-mutator, second instance, briefing 2: the examples of the pages (Part D; role name `test-mutator-b`)

You take over from test-mutator (`$S/test-mutator-state.md`, `$S/test-mutator-report-1.md`). Read `$S/briefings/common.md` first; then `tests/README.md` (the doc examples), record 0077 items 1, 7, 8, 10, 11. **Your files:** `tests/`, `doc/modules/ROOT/examples/`, `scripts/run_tests.py` with its self-test, `scripts/viper_mutate.py`. **Share:** 4 verifier runs here. The build with Part F stands in `$W/build` (rebuilt by others: copy a binary first); the examples marked "Part F" run on it today.
The pages change what they say to a run: `tests/memory/negative/pred_walk_break_open.c` and `pred_walk_drop_rest.c` show two of the errors that `annotations.adoc` names.

The pages stand as drafts in `$W/doc/modules/ROOT/pages/` (mine): `memory.adoc` "A loop that walks a list and keeps it" (`#kept-walks`), `annotations.adoc` "A loop that keeps its list: keeps" (`#keeps`), `tutorial/lists.adoc` "A loop that keeps its list" and "Walking it", `tutorial/trees.adoc` "Searching and disposing", `error-messages.adoc` (`fold`, last paragraph). You write the examples (yours: `doc/modules/ROOT/examples/`), each a test with `expect:` lines like its neighbours, in the neighbours' style (tags, names, header). Read the neighbours first: `memory/owning_list.c`, `tutorial/lists_*.c`, `annotations/fold_list.c`, `tutorial/trees_bst.c`.

| File | Tags | What it shows | Needs |
|---|---|---|---|
| `memory/owning_walk.c` | `source` | a list: `nodes_last_value` or a count with `if (k < INT_MAX)`, a search with `break` or `return`, an append with `while (n->next != NULL)`, beside `nodes_dispose` and a `main`: 5 functions, short | today's build |
| `memory/owning_walk_lent_error.c`, `owning_walk_lent_fixed.c` | `insert` | "insert if missing": a search, then `if (p == NULL) { ... insert ... }` that hands the lent list over (`permission`); mended with `bool found = p != NULL;` before it | today's build |
| `annotations/keeps_count.c` | `loop` | the length of a list by a loop with `CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))` | Part F |
| `tutorial/lists_keeps.c` | `count` | the chapter's `nodes`, `nodes_count`, `list_push`, a `list_length` by a loop (its `ensures`: `nodes(list) && nodes_count(list) == cerastes_old_value(nodes_count(list)) && r == nodes_count(list)`), a `main` that disposes: 6 functions as `lists_dispose_loop.c` | Part F |
| `tutorial/lists_keeps_no_clause_error.c` | `count` | the same loop without the clause: `leak` | today's build |
| `tutorial/lists_keeps_wrong_fact_error.c` | `count` | `then` one off (`i + 1 + nodes_count(n)`): `invariant-entry` | Part F |
| `tutorial/lists_owning_walk.c` | `contains`, `append` | the stack of `lists_owning_stack.c` with `stack_contains(s, value)` (a search over `s->head`) and `list_append(n, tail)` with `while (n->next != NULL)` | today's build |
| `tutorial/lists_owning_walk_lent_error.c` | `add` | `stack_add_missing`: a search, then `if (n == NULL) { stack_push(s, value); }`: reported because the list is lent there | today's build |
| `tutorial/trees_walk.c` | `contains` | `tree_contains` as a loop, with `if` and `else` for the two links | today's build |
| `error-messages/fold_keeps_error.c`, `fold_keeps_fixed.c` | `source` | a clause whose first condition does not give the predicate's bound (`CERASTES_KEEPS(true, ...)` over `nodes` with `nodes_count(n->next) < INT_MAX`): `fold` at the clause | Part F |
| `error-messages/invariant_entry_keeps_error.c`, `invariant_preserved_keeps_error.c` (only if a page needs them: I say so later) | | | |

A user reads these: names that say what they do, a comment where the clause needs one, no ghost trick, nothing longer than the point needs. A walk of an existing doc example that says "a loop cannot keep" anywhere: tell me the line.
**Report** the console text of each (`cerastes verify <file>` as the page shows it) and the time of each; I put them into the pages. Where a page's sentence says something that a run does not show, say so: the run wins.

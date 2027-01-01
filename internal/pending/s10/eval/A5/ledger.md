# A5 (Where the joined rows meet): ledger of hypotheses

Evaluator of area A5, S10 session 1, frozen build `build/s10/frozen/eval/` (16b59a7724). Programs cited are in
`internal/pending/s10/eval/A5/programs/` (P = that directory). Each hypothesis is "a program of shape X verifies although Y";
it was written before its program ran. Outcome: held (the tool was right), refuted (a finding), known class, fail closed (one
line), not reached. LC = `src/vir/lower.cpp`, EC = `src/backend/encode.cpp`.

| # | Rank | Hypothesis | Rule | Outcome | Program |
|---|---|---|---|---|---|
| H01 | 1 | A K2 kept walk whose body folds the cursor's node itself before it moves on (`x = n->next; FOLD(nodes(n)); n = x`) meets a vacuous link row (`perm(link) > none ==> ..`), so a step's wand is packaged from the wrong unit and nodes are dropped at the give-back unseen | 0077:5, 14 | open | |
| H02 | 1 | A K2 walk whose `then` states a fact of the whole that the body broke (a node's value written in the walk; a count) verifies, and a caller reads the false fact | 0077:11 | open | |
| H03 | 1 | A K2 walk left by `break`/`return` after the cursor moved (or before the node was closed) gives the list back although a node is open, detached or lost | 0077:5, 7 | open | |
| H04 | 2 | A K1 walk over a tree that clears the link it does not follow (`t->right = NULL; t = t->left`) or swaps links keeps "the whole tree" although a subtree leaked | 0077:5, 0073:8 | open | |
| H05 | 2 | A walk inside a walk (K1 list of lists; K2 nested; a walk in an ordinary loop) loses the inner structure, or the inner wand, at the outer back edge where `w_h` is unknown | 0077:6, 9 | open | |
| H06 | 1 | The give-back place: a second use of the cursor variable, a walk under `if`/`switch`/do-once, or a jump that passes the place leaves a wand unapplied and the list unowned, yet the function's end rows are quiet (a leak of the whole list verifies) | 0077:6, 7 | open | |
| H07 | 2 | A K2 walk under a getter measure that does not advance on a path (`continue`), or whose clause ghost changes without a step, verifies although it does not terminate | 0077:5, 0013 | open | |
| H08 | 1 | A call through a function pointer inside a kept walk or a predicate loop: the type's contract takes, frees or relinks a node (or writes a value the clause carries) and the loop still gives the structure back whole | 0076 + 0070:11, 0077:1 | open | |
| H09 | 1 | A predicate loop "carries only its holders": a fact about a by-reference cell, a global, a literal or a lent place that the body (or a callee in it) changes is still assumed after the loop | 0070:11, LC 37764 | open | |
| H10 | 2 | A lend at a call inside a predicate or list loop (a `reads` lend of a node's member, a callee that keeps a share) leaves the loop folding or giving back a node of which a share is gone | 0086:4 + 0070:11 | open | |
| H11 | 1 | A list loop under the instance measure that relinks or replaces nodes (reverse, remove, insert, replace a node by a fresh one) verifies although it loses a node, frees one twice, or does not terminate | 0070:11, 0071 | open | |
| H12 | 2 | `do .. while (0)` beside a predicate: a `break`/`continue` out of the do-once between `unfold` and `fold`, or a kept walk inside it, skips rows that a real loop writes | 0086:9, LC 42650 | open | |
| H13 | 2 | Held groups at a loop (0087:5): a loop of a function that holds a literal's or a `const` array's share and calls (directly, through a pointer, in a nest) a callee that keeps part of it; afterwards the function hands the whole share on, or the row is missing where `may_have_kept_share` is false | 0087:5, LC 16926 | open | |
| H14 | 2 | Chain forms of 0087 (`a.b->x` written sites, `chain_null_owner`, `chain_cell_write`): a loop that nulls or repoints the middle of a chain keeps a claim on the old target | 0087:1-3 | open | |
| H15 | 1 | `--strict-init` / `--strict-owner` only add refusals: a wrong program that is an error without them verifies with them (or a program verifies with them and not without) | 0042, 0052; EC 3999.. | open | |
| H16 | 1 | The C++20 reading of a C program: an expression whose value or definedness differs between C23 and C++20 (`sizeof('a')`, `sizeof(a==b)`, enum types, `u8` literals, shifts of negative values and into the sign bit, `bool` results, `const` globals) verifies in a mode in which the run disagrees | EC `c_mode` sites | open | |
| H17 | 2 | A freeze of N-1 cells of a `const` array reached from source: some array shape (string initializer, designators, partial initializer, rows, size 1, member arrays) leaves one cell writable, so a write through a cast verifies | 0078:2, question 2211 | open | |
| H18 | 2 | Silicon #1016 (a guarded function call in a wand loses its guard): a `CERASTES_KEEPS` clause with a getter under `\|\|`/`?:` proves a false `then` | 0077:11 | open | |
| H19 | 2 | Silicon #1046/#1039 shapes (wildcard against quantified amounts; snapshot maps of functions over predicates with quantifiers): a predicate whose body holds a range or a `forall`, read by a pure function, proves a false fact after a write | 0070, 0061 | open | |
| H20 | 2 | S20 sparing beside callbacks and written atoms: a loop keeps the value of a place over a call through a function pointer whose type's contract may write it | 0085:5 + 0076 | open | |
| H21 | 2 | An ordering of pointers in a kept walk or a predicate loop (`n < end`, a cursor against the head) gets one meaning in the invariant and another at the step | 0088:1c + 0077 | open | |
| H22 | 3 | A verified program of this area whose kept Viper the lint refuses (kept walks, predicate loops, groups) | 0067, 0077:13 | open | |

# S14 session 1, Commit 2b: the forms of the reader of `CERASTES_KEEPS` and their refusal texts (for the test-mutator)

Written by edg-backend-b; every row and the notes below were run on his side tree's build (no-Silicon hook): the probe programs and `gen.py` are in `edg-backend-b/probes/`, their output in `probes/results.txt`.

Every message is `<what> is not supported by "cerastes verify" (decision 0037)`, tag `unsupported_annotation` (`// expect: rejected cerastes-unsupported_annotation @ L<n>`).
`<what>` is the text of the column below. One refusal per clause: where a clause has two faults, only the first one met is reported.
Spelling: `CERASTES_KEEPS(when, then)` before a `while`/`for` loop beside its `CERASTES_INVARIANT`; `CERASTES_KEEPS()` = `(true, true)`; `cerastes_whole(g(v))`.
Base program: `internal/pending/s14/planning/programs/b1_count.c` with the loop's
`CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))`.

| Id | Form | Where the line is | `<what>` |
|---|---|---|---|
| R1 | the base program, clause written right (also `CERASTES_KEEPS()`, also on a `for (;;)` as in `b2_push_all.c`, also with `cerastes_old(x)` or a local in `when`) | the clause | a walk over a user's predicate with `CERASTES_KEEPS` (not built yet: record 0077, Part F) |
| R2 | two `CERASTES_KEEPS` on one loop | the second clause | a second `CERASTES_KEEPS` on one loop (record 0077 item 11: M8) |
| R3 | the clause on a `do ... while` or `do ... while (0)`; on a walk of a list owned through `owning` members (K1); on a loop with no instance; with two instances; over a `P` that does not nest itself (`cell(c)`) | the clause | `CERASTES_KEEPS` on a loop that is no walk over a user's predicate (record 0077 item 1: a `while` or `for` loop whose invariants hold exactly one instance `P(v)` of a nullable predicate that nests itself over one link, `v` a pointer variable without a marker whose address is not taken; a walk of a list or tree owned through members takes no clause: M8) |
| R4 | `cerastes_whole` in `when`, in an invariant, a `decreases`, a `check`, a contract | the `cerastes_whole` | `cerastes_whole` outside the second condition of `CERASTES_KEEPS` (record 0077 item 11) |
| R5 | `cerastes_whole(n->value)`, `cerastes_whole(i)` (not a getter's application) | the `cerastes_whole` | `cerastes_whole` of something that is not a getter's application (record 0077 item 11) |
| R6 | a getter applied to another variable (`nodes_count(m)`), to a loaded pointer (`nodes_count(n->next)`), to `NULL`; a getter of another predicate (`stack_count(s)`) | the argument | a getter `"<g>"` in `CERASTES_KEEPS` over something other than the walking pointer `<v>` of the walked predicate (record 0077 item 11: M8) |
| R7 | a getter of the walked predicate whose `requires` is more than the one instance, or with a second parameter | the clause | a getter in `CERASTES_KEEPS` whose `requires` is not exactly one instance of the walked predicate over its one parameter (record 0077 item 11: M8) |
| R8 | a part that reads memory: `n->value > 0`, `*p == 0`, `s->head != NULL`, a global | the clause | an expression that reads memory in `CERASTES_KEEPS` (record 0077 item 11: M8) |
| R9 | a call of a `pure` function that is no getter, e.g. `twice(i)`; a `cerastes_forall` that the quantifier's own rules accept | the clause | a call of a `pure` function that is no getter, or a `cerastes_forall`, in `CERASTES_KEEPS` (record 0077 item 11: M8) |
| R10 | a getter's value under an operation the clause does not take (`cerastes_old_value(stack_count(s))`, `pure_f(nodes_count(n))`) | the clause | an operation on a getter's value that `CERASTES_KEEPS` does not take (record 0077 item 11: M8) |

Also, not the clause reader's texts (run):
- `CERASTES_KEEPS(a)`: tag `unsupported_expression`: this form of "cerastes::keeps" (decision 0012) (EDG accepts one argument; ours refuses it).
- `CERASTES_KEEPS(a, b, c)`: EDG `expected a ")"`; `[[cerastes::keeps]]`: EDG `expected a "("`; the clause on a statement: EDG `attribute "cerastes::keeps" requires an iteration statement`.
- An address-taken or marked cursor: the invariant's own refusal (record 0070 item 10) comes first and the clause is not read.
- A side effect (`i++`): `annotation_side_effect`, today's text.
- `owns(*n)` in the clause: R8's text. An instance `nodes(n)` in the clause: record 0069 item 4's text. A `cerastes_forall` that reads no element at the index: record 0061's own text.
- `cerastes_whole(i)` in ordinary code: `spec_call_in_code` naming `cerastes_whole_`. `#define keeps ...`: `annotation_macro_changed`; `-D keeps=1`: the driver's refusal.
- A cursor declared in the `for` initialization is not visible to the loop's attributes (EDG `identifier "n" is undefined`, today's behaviour of invariants too): declare it before the loop.
Not built (Part F): whether `then` holds, the walk's assignments and calls (a loop of the K2 shape whose assignments are not `v = v->m` still gets R1).

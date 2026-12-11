# il-analyst report 1 (M4.5f3 session 2, Part B): F3's file list predicted, item 10's rows, the VIR forms needed

Outcome: F3 is exactly the plan's five programs (10 `.vpr` and 10 `.map`, c23 and c++20 each); no file outside the list
changes, no self-test case changes. Nothing was built or run (no src edit, no verifier run; 0 of 3 used). Claims are
[R] (read in code or in output I produced: file, line or command) or [I] (inferred).

## 1. F3: which existing programs' Viper changes

Method [R]: every loop that holds two instances emits one pair row whose map text is "this loop's invariant needs X and Y,
but they may be for the same object when the loop begins / when an iteration ends" (`src/vir/lower.cpp:10351-10358`,
`instance_rows`). I grepped that text in every `.map` of the frozen base (`build/m4.5f3/s2/base/vpr`, 10174 files, doc
examples included) and in the self-test base (`build/m4.5f3/s2/base/selftest`, 8722 files):

    grep -rl "this loop's invariant needs .* and .*but they may be for the same object" base/vpr --include='*.map'
    -> 24 files = 12 programs x 2 modes; selftest: 3 cases (listpc_two_lists, pl_two_instances,
       pl_two_chunks_unit_row_fails_at_back_edge)

The pair texts name the two instances; classified by predicate [R: the `grep -o` of the texts]:

| program (tests/memory/...) | the pair | same nullable user predicate? | F3 |
|---|---|---|---|
| `pred_loop_pair.c` | `nodes(a)` and `nodes(b)` | yes (`nodes` is nullable: `n == NULL \|\| ...`) | **yes** |
| `negative/pred_loop_pair_two_nulls.c` | `nodes(a)`, `nodes(b)` | yes | **yes** (verdict flips: the pinned false alarm goes away, F3 retires it) |
| `negative/pred_loop_pair_alias.c` | `nodes(a)`, `nodes(b)` | yes | **yes** |
| `negative/pred_loop_pair_back_edge.c` | `nodes(a)`, `nodes(c)` | yes | **yes** |
| `negative/pred_loop_back_edge_two_chunks_dropped.c` | `nodes(a)`, `nodes(b)` | yes | **yes** |
| `own_list_loop_two_instances_written.c`, `negative/own_list_loop_two_instances_written_leak.c` | "the list `a` owns" and "the list `b` owns" | no: a node (list) predicate; has its own rule (record 0073 item 6, `is_list_predicate`, lower.cpp:10337) | no |
| `own_tree_loop_two_instances.c`, `negative/own_tree_loop_same_instance.c`, `negative/own_tree_loop_back_edge_same.c` | "the tree `a` owns" and "the tree `b`/`c` owns" | no: node predicates | no |
| `negative/own_list_loop_beside_user_instance_no_progress.c`, `negative/own_list_limit_loop_list_beside_user_instance.c` | "the list `n` owns" and `items(m)` | no: two different predicates | no |
| selftest `listpc_two_lists` | list instances | no | no |
| selftest `pl_two_instances`, `pl_two_chunks_unit_row_fails_at_back_edge` | `cell(d)` and `cell(e)` | no: `cell` is NOT nullable (its invariant lines read `((d != null) && acc(P_cell(d), write)) && acc(lvloc(...).lv, write)`, base `pl_two_instances.vpr:106-107`), item 10 is for a nullable predicate; the strict row stays | no |

So the rule I will build (positive identification): a loop's (`LoopEntry`/`LoopEdge`) instance rows, for the pair (i, j) of
instances of ONE predicate that is a user predicate (`!is_list_predicate`), `pbody.nullable`, and that has EXACTLY two
instances in the loop's invariants. Everything else (three or more instances of one predicate; pairs of different
predicates; node predicates; non-nullable predicates; `InstMode::Call` and `InstMode::Return`) keeps today's text byte
for byte. [I: byte-identity of everything else is what the regeneration against base will show.]

The five files' Viper change in both modes and no other file: each has exactly one loop with the pair (one entry pair row,
one back-edge pair row; map: 1 "when the loop begins" + 1 "when an iteration ends" each, [R] the grep above).

**Predicted outcomes** (the plan says "outcomes kept"; mine, [I] from the rows and one-error-per-path Silicon behaviour
shown by `s60_c_equal_not_null_fail.vpr:2`: "the pair row ... fails at the entry (the counted row fails too, it is the next
assert)" with one expected error):
- `pred_loop_pair.c`: `requires ... a != b`: pair row passes, counted row needs `write`: verified.
- `pred_loop_pair_alias.c` (`b = a`, `b == NULL` aborts, so `a == b != NULL`, one instance held): pair row `(a != b) || (a == null)` FAILS first, `permission` at the invariant line, one error; the counted row would fail too but Silicon stops the path. Pair-first order matters here (see 2): it gives the apt text "they may be for the same object".
- `pred_loop_pair_back_edge.c` (`c = a` in the body, `a` may be null): at the back edge the pair row fails (a non-null possible): one `permission` at L76 (body's closing brace).
- `pred_loop_back_edge_two_chunks_dropped.c` (`a != b` required, body frees `b`): pair row passes, the counted row's condition `a == b` is false on the path so it asks `write` and fails: one `permission` at L75 (closing brace). Same line, but the TEXT is the counted row's, not the pair's: the counted row's text must be true when `a != b` too (see 2).
- `pred_loop_pair_two_nulls.c`: `a == b == null`, two `P(null)` folded: pair row passes (`a == null`), counted row asks `2 * write` and the function holds two: **verified** (F3's flip; the test is the test-mutator's to retire/replace; I do not touch tests/).
These need the five programs' Silicon runs (the orchestrator's), not asserted here.

Self-test cases whose output item 10 changes: **none** [R: the three cases above are the only self-test loops with a pair row, none a nullable user predicate]. New cases for item 10 are mine to add (nullable user predicate, two instances: entry and back edge; twins `a`==`b` non-null; three instances keep strict; list/different predicates unchanged; a call keeps strict).

## 2. Item 10's emitted rows and map texts

Shape verified by S60 (c): `tests/viper-smoke/memory/s60_c_reverse.vpr:83-87` and the back-edge copy at 132-136 [R]:

    assert perm(P_nodes__1(v_n__1)) >= write                                        (instance i, held)
    assert (v_n__1 != null) ==> (perm(lvloc(block_of(v_n__1)).lv) == write)         (instance i, liveness)
    assert (v_n__1 != v_m__2) || (v_n__1 == null)                                   (the pair row: NEW text)
    assert perm(P_nodes__1(v_m__2)) >= ((v_n__1 == v_m__2) ? (2 * write) : write)   (instance j, the counted row: NEW)
    assert (v_m__2 != null) ==> (perm(lvloc(block_of(v_m__2)).lv) == write)         (instance j, liveness)

Today's order is all instances' rows, then the pairs (lower.cpp:10337-10359); for item 10's pair I will emit the S60 (c) order
(the pair row between instance i's rows and j's), so that a failure with both rows false reports the pair row (alias:
the true cause) and so the emitted text is exactly the verified fixture. The row order of every other loop does not change.
The no-fold: nothing inserted (`fold_on_demand` runs only for `is_list_predicate`, lower.cpp:32409-32428).

Two lowering details [R/I]:
- `2 * write` has no LExpr form today (`lowered.h` has `PermDiv` only; `Ite` is Perm-valued). I add one: `BinOp::PermMul` with the one builder `perm_twice(E)` (an Int literal 2 times a Perm), printed `(2 * <perm>)`, exactly the fixture's text; the lint-owner must accept the line shape `assert perm(P(x)) >= ((a == b) ? (2 * write) : write)` (a Perm `?:` under `>=`). [I] tell the lint-owner via the orchestrator when the first file is emitted.
- the rows' owner: `loop_unit_rows` maps a row to its instance by counting (lower.cpp:32432-32447); I replace the counting by an owner the rows carry (an optional out-vector of `instance_rows`), same result for every legacy row (held/liveness: own instance; legacy pair rows: the last instance), the item 10 pair and counted rows: the LATER instance j (entry: j's own conjunct loc; back edge: the body's closing brace with the note at j's conjunct, as every loop row has it).

Texts (category `permission`, both rows at instance j's conjunct at the entry; at the back edge at the closing brace with the note "this is the loop invariant"):
- pair row (text unchanged, still true): "this loop's invariant needs `nodes(a)` and `nodes(b)`, but they may be for the same object when the loop begins" / "... when an iteration ends".
- counted row (new, true whether or not `a == b`): "this loop's invariant needs `nodes(b)`, held twice when `nodes(a)` is for the same object, which the function does not hold when the loop begins" / "... when an iteration ends". (The two-chunks test's failure has `a != b`: the text still reads right there.)
- instance i's rows and instance j's liveness row: unchanged texts.

## 3. VIR forms I need from the edg-backend (Part B's reader), and what I will accept

Today's checker refuses each of these; I change check.cpp with the lowering, positive identification each:
1. **Seq-valued getter** (`node_values`, `stack_values`): a `Function` `pure`, `ret = Seq(T)`, `requires_` exactly one instance over its one pointer parameter (`is_single_instance_getter`), `decreases_` its instance as an integer getter's; `pure_body` = `Unfolding{a = Instance(Formal 0), b = value}` with `type = Seq(T)`; `value` over {`SeqEmpty`, `SeqOne` (element exactly T: converted first), `SeqCat`, `Cond`, `Apply` of a Seq getter on the nested link read (`is_nested_application`), `SeqTake/Drop/At/Len` as in a pure body}. Today `seq_type_gate` (check.cpp:8035) refuses `Unfolding` ("a sequence value from a node that is none of ..."): I add `Unfolding` (only as a getter's whole body), and `OldValue`.
2. **`OldValue{a = Apply(Seq getter, bare Formal/Local args)}`** with `type = Seq(T)`, in an `ensures` and a loop invariant (record 0069 item 10, 0070 item 9), also as an operand of `SeqEq`, `SeqCat`, `SeqTake`..., or an argument of an `Apply` (`seq_reverse(cerastes_old_value(stack_values(s)))`, `pred_seq_stack_reverse.c:46,51`). The reader sets nothing new; the gate must see it.
3. **Measure**: a `decreases_` clause or a loop measure clause whose `expr` is `SeqLen{a = Apply(Seq getter, bare arg), len_exact = true, type = size_t}` (the whole component; the parent is null and `in_measure_`, as check.cpp:8151 has it). Today `getter_measure_rules` (check.cpp:8591) admits only a component that IS an `Apply`; I extend it to `SeqLen(Apply)` and make `apply` admit the application under it. The reader must not insert a Convert or an Apply wrapper.
4. **Predicate value clause** (`nodes(n) && cerastes_seq_len(node_values(n->next)) < INT_MAX`, `pred_seq_nodes_get_sum.c:34`): `PredicateBody::ValueClause{op, lhs, rhs}` with `lhs = SeqLen{Apply(getter, Deref(MemberAddr(Formal0, link)))}`; `len_exact` true is accepted as the clause's own operand (no parent comparison node exists there: I add a `value_clause_rules` case; the clause is a comparison, so the length is exact, record 0074 item 6); `rhs` a Const (or widening Convert of one) of the same type. Equality of sequences in a clause (record 0074 item 3, plan §1 row 5): `op` Eq/Ne, both operands `Apply` of Seq getters on the link read, or `SeqEmpty`; question to the orchestrator and edg-backend: does the reader build that now? I build the `SeqLen` clause as the acceptance needs and the `==`/`!=` form if the reader sends it; any other sequence operand in a clause I refuse with an internal error from the checker ("`_at`, `_take`, `_drop` in a value clause: M8").
5. A getter's **parameter** stays a pointer (the check.cpp:2672 gate "a getter's parameter is its instance" stays); a Seq-valued getter in a `pure` body that is no getter, in a `check` or ghost code: unchanged (A3's rules).
6. Applications inside predicate bodies and getters need no new VIR; `Apply.type == callee->ret == Seq(T)` exactly (checker line `e.type != f.ret`).

Questions for the orchestrator (none blocks report 1):
- Q1. Item 4 of 3 (the value clause with `SeqLen`) is not in my briefing's list of five steps but `nodes_get_sum` needs it; I take its checker + lowering (the predicate body's `sq_len(pg_...(next)) < 2147483647` and the `fold`'s value-clause row). Confirm, and say whether `==`/`!=` of sequences in a clause is to be built now (plan §1 row 5 says "length or equality") or pinned M8 (record item 3 allows them).
- Q2. The `2 * write` form: any objection to a new LExpr builder `perm_twice` (lowered.h/.cpp + emit.cpp, mine)? Alternative `(write + write)`, not the verified fixture's text.

## 4. Order of work after the hand-back (each with self-test cases, positive and rejection)
1. item 10's rows (new `src/viper/selftest_cases62.inc`, `git add -N` by the orchestrator: name `selftest_cases62.inc`), 2. `pg_` Seq[Int] getter, 3. entry-value ghosts, 4. measures, 5. value clause, 6. check.cpp gates. I tell the orchestrator when the first `pg_` of type `Seq[Int]`, the first sequence measure and the first item 10 rows are emitted (the `.vpr` paths). State file: `build/m4.5f3/s2/il-analyst-state.md`.

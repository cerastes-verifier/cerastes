# test-mutator report 1 (M4.5f3 session 1: sections 1, 2 and Commit R's lines)  -- 2026-12-10

Outcome: F1 to F4 lists computed by rule; **two files outside the plan's F3 list found (both refusals, see F3: a STOP
candidate by the letter of the briefing, in my reading no flip)**; the base regeneration was used for F2; Part A pre-registered
(`test-mutator/part-a-tests.md`, 24 positives, 32 error twins, 12 pin files, 2 harness items); Commit R's 20 lines are
done (diff below). No `src/` or `expect:` line touched; no verifier run started by me; no process left.
Scratch and scripts: `build/m4.5f3/s1/test-mutator/` (f1-*.txt, f2_scan.py, f2-*.txt, f3_scan.py, f3-list.txt, f4-*.txt,
commit-r.diff, part-a-tests.md). [R] = read/produced this session.

## F1 (Commit R)
Rule [R]: `git grep -n "M4.5f3" fff1fa2f -- src scripts doc tests` (at the base commit; the working tree now shows 46 because the
orchestrator already changed 4 doc lines). Result: **50 lines = 26 src (6 files) + 0 scripts + 5 doc (3 files) + 19 tests
(19 files)**, the plan's numbers, the same files as `backend.md` §3 (checked by name; lists in `f1-lines.txt`). Case-insensitive
and spaced spellings add nothing. Every one of the 19 test lines fits a row of `commit-r-homes.md`.
`internal/notes/m8.md`: the plan says `:414`, the actual lines at `fff1fa2f` are **366, 405, 479** (the three old mentions) plus
571, 573, 590, 594 (the planning's own text, already about the re-homing); `:414` has no M4.5f3 (the plan's number is stale).
Mine, done: 19 test comment lines + `doc/modules/ROOT/examples/annotations/predicate_in_range_rejected.c:3`. `git diff --numstat`:
20 files, 20 insertions, 20 deletions; no `expect:`/`mode:`/`twin:` line in the diff; `grep M4.5f3 tests doc/modules/ROOT/examples`
now 0; `run_tests.py --check-headers` 8583 of 8583 ok. The diff: `test-mutator/commit-r.diff` (-U0). The rewordings:
insertion/merge/quicksort -> "... needs an array's values as a sequence: M8"; array_rows_struct_elem_value_limit,
matrix_value_limit_eight, matrix_value_reject_reads, struct_array_reject_limit, struct_array_reject_result_decay,
struct_member_array_struct_reject_forms -> "array values: M8" (result_decay: "(array values: M8; M4.5e1e2 built ... so this row is
array values' alone)"); own_list_limit_loop_write_refold "a listed limit, home M8"; own_list_loop_walk_keeps "(a magic wand: S14, needs
segments)"; own_nodes_limit_loop_calls_cycle "...per snapshot; a listed limit: M8"; own_tree_rec_limit_borrow_then_recurse "a listed limit,
home M8"; pred_reject_body_range "M4.6's planning may take one for strings"; pred_reject_predicate_forms "a value parameter M8
[question 548, question 576]"; pred_reject_two_parameters "(home M8, question 576)"; pure_check_unfold_limit and _steps "a listed limit
(M8); a lemma (record 0074) can hold the steps"; cell.c "M8, question 576"; the doc example "(home: M8, question 576)".
Wording choice the orchestrator may want to change: the sort tests now say M8 (array values as sequences) as the table says.

## F2 (Part M, session 4)
Rule [R] (`f2_scan.py`): in the base regeneration `build/m4.5f3/s1/base/vpr` (9974 files), a Viper `decreases` line whose whole
measure is one predicate instance `P[A-Z]*_name__N(identifier)`; classified by the enclosing `method`/`function` and the indentation
(method 2 spaces, loop deeper). A getter measure `(G ? pg_x(p) : 0)` is a value, not an instance, and is not counted.
Result [R]: **760 .vpr files; 322 method lines, 456 loop lines, 226 function lines.** Per **test** (the two modes agree for every
test, checked): **267 tests have a method or loop instance measure** (161 method lines and 228 loop lines per mode): 149 in
`tests/memory/negative`, 96 in `tests/memory`, 22 doc examples (`annotations` 2, `error-messages` 8, `memory` 2, `tutorial` 10), 0 in
`tests/long`, `scalar`, `vlibc`. These are the tests whose `.map` gains rows, `.vpr` unchanged (`f2-tests.txt`). **113 further tests
have only a Viper *function* with an instance measure** (a recursive getter `pg_`/`pf_`, `decreases P_nodes__1(p)`; `f2-function-only-tests.txt`):
item 20 says "the `decreases` line of a method, and of a loop", so these would gain nothing; **if the il-analyst finds the same
failure at a function's measure, they join F2** (question for the orchestrator). No test in `tests/` other than the 267 and
the 113 matched. The plan lists no test names for F2, so there is no file to compare (no STOP).
Lint maps [R] (`f2-testdata.txt`): `scripts/testdata/predicates/` holds **28 `.vpr` with a `.vpr.map` each that hold such a
line**: 23 with a method or loop line (list_call_leaf, list_loop, list_loop_alloc, list_loop_call_null, list_loop_create,
list_loop_handover, list_loop_nested, list_loop_node_site, list_loop_site, list_rec_dispose, node_folders, node_shelves,
payload_bool, payload_char, payload_enum, payload_i128, payload_int, payload_loop, payload_two_types, tree_loop_call_null,
tree_loop_descend, tree_rec, tree_rec_insert) and 5 with a function line only (getter_nullable_leaf, pred_loop_len_measure,
pred_loop_popn, pred_loop_popn_overflow, pred_rec_getters). Other testdata directories: none. Hand-written
`tests/viper-smoke/memory/s5[789]_*.vpr` also hold such lines but have no map and no emitter: unchanged. Not checked: whether the VIR
self-test cases (`src/viper/selftest_cases*.inc`) compare maps (il-analyst's).

## F3 (Commit 2, session 2)
Rule [R] (`f3_scan.py`): a `CERASTES_INVARIANT(...)` or `[[cerastes::invariant(...)]]` in tests/ or the doc examples that applies
one user predicate (a name declared `CERASTES_PREDICATE` in the file or an included header of its directory) twice. Result: **7 files**
(`f3-list.txt`):
- the plan's five: `negative/pred_loop_pair_two_nulls.c` (retired), `memory/pred_loop_pair.c`, `negative/pred_loop_pair_alias.c`,
  `negative/pred_loop_pair_back_edge.c`, `negative/pred_loop_back_edge_two_chunks_dropped.c`;
- **two the plan does not name** (both `rejected cerastes-unsupported_annotation @ L75`, no Viper): `negative/pred_loop_reject_instance_loaded.c`
  (`nodes(n) && nodes(n->next)`: the argument is a loaded pointer) and `negative/pred_loop_reject_instance_twice.c` (`nodes(n) && nodes(n)`: the
  same variable twice). By the briefing's letter this is a STOP: reported here. My reading: item 10 changes the pair row between
  `P(a)` and `P(b)`; these two pin positive-identification refusals (argument must be a pointer variable; "the argument of at most
  one instance of that loop") that item 10 does not lift, so their verdicts must stay; but the reader change must keep them. Orchestrator
  to confirm (add them to the "outcomes kept" list, or tell edg-backend that item 10 touches those refusals).
Only `nodes` has such invariants (no other user predicate; owning-field list predicates are not covered by the rule: item 10 names
user predicates). Not found by the rule, as expected: loops over `own_list_*` pairs.
`memory.adoc` lines 2720-2722: not re-read (orchestrator's page; it is already being edited).

## F4 (Commit 4)
Rule [R]: tests that depend on how EDG treats (a) an attribute-declaration `[[...]];` at file scope: **none** (no `[[..]];` at
column 0 in tests or examples, C or C++; `f4-candidates-attr-null-stmt.txt` lists the 30 files with the attribute on a null
statement in a block, all indented); (b) an unregistered attribute's argument: **38 files** with `[[unreg_ns::..(args)]]`, `[[foo::]]`,
`[[ceraste::]]` etc. (14 of them with walker goldens under `tests/il/`: `f4-candidates-unregistered-ns.txt`); (c) a `cerastes::` name that
is not registered (`assert`, `require`, `no_dangling`): 4 files (`f4-candidates-unknown-cerastes-name.txt`). The series only changes
registrations that declare a declaration/statement argument, so none should move; this is the watch list for Commit 4's
byte-identical proof, not a finding.

## Part A's tests (section 2)
`build/m4.5f3/s1/test-mutator/part-a-tests.md` (read it; the shape is: A. 24 positives `tests/annotations/seq_*.c`; B. 32 error twins
(11 row twins `out-of-bounds`, 11 wrong-claim twins, 4 `conversion` twins for item 6's positions, 6 element-range twins); C. 12 pin files
(`rejected cerastes-sequence`/`spec_call_in_code`, several rejections per file where the declarations are separate); D. the `-Wpedantic`
self-test case with its failing twin; E. a row-to-twin table for `viper_mutate.py`; F. four questions).
Points the orchestrator should decide or know:
1. `tests/annotations/` has no verified test today (front-end tests only); the plan puts Part A there, and the harness, `rejections.py` and
   `regen_vpr.py` accept it; the existing `pure_*` tests live in `tests/memory`. Default: as the plan says; `tests/README.md` gets a row.
2. **Item 6's initializer position cannot be tested in Part A** (a sequence in an initializer is code, refused, until Part G). Its pair goes to Part G.
3. Item 4's implied `requires`/`ensures` cannot be violated by any user program (a bad element is caught at its producer, `_of`), so those
   facts have only positive tests (A19, A20) plus "nothing else assumed" twins (B31, B32): a mutation that drops the implied
   `ensures` is expected to survive `viper_mutate.py` unless a positive test is counted; I will say so as "redundant, by construction" unless the
   il-analyst makes it observable.
4. Forms a later part builds (sequence getters, entry values, a sequence in a value clause) get no Part A pin: it would flip in Part B outside
   F1 to F4. Sets and multisets have no spelling: nothing to pin.
5. Unknowns that will be question-160 corrections at first run: where a rejected member/global is reported (declaration or first use); whether the
   encoder reports every rejection of a multi-rejection file; which operators EDG refuses before the back end (`s + 1`, `s[0]`).
6. Is `bool`/enum an element type? (item 1 says "integer type"). Default: no test until said.
The files are not written yet (after record 0074 is filed); they will then be run once each on the build the orchestrator names.

## Not run / not done
No verifier runs; no `run_tests.py` other than `--check-headers`. The harness self-test (`test_run_tests.py`) not run (no harness change yet).
Section 4 (S60 fixtures) not started: the directory `build/m4.5f3/s1/s60/` has only `out` and `tools` so far.

# mutator-tests3, report 2 (M4.5e3 session 5): the index pair, the moved pair, the final runs. Files are final (23:13Z)

On W's build of 22:37Z (W/build/cerastes; `find src include -newer` it: only selftest_cases115.inc, not mine). Real Silicon through memrun, both modes.

## Final runs (after the last edit of a test)
- All must-fail and pin files of the commit, 3 at once: 20 files, 40 runs, 0 failed (mutator-tests3/final_neg.log).
- All positives of the commit: `forall_argument_reads_{check,forms,index,loop,roots,stack}.c` and the two doc positives: 52 passed, 0 failed, native-ok clang 16 GCC 16 (final_pos.log).
- `run_tests.py --check-headers`: 16087 of 16087 ok, 0 orphan goldens. `git diff --check HEAD -- tests doc/modules/ROOT/examples`: clean (the blank line at check_wrong L140 is gone).
- W's lint (blob d9c5ed3b) over the Viper of every new test file: 50 files clean.
- Before that, the 18 older files, the gap drafts and doc examples on the same build: 90 passed, 0 failed (final.log, 22:58Z). S15's rules changed no outcome.

## Index pair (Audit C SF1), outcomes as pre-registered
- `memory/forall_argument_reads_index.c`: verified + native-ok. a[a[0]] of a local array in a `check` and a loop, each also after a write that moves the index; s->items[s->top] in a `check`.
- `negative/forall_argument_reads_index_wrong.c`: check L26, check L36, invariant-preserved L45, check L63.
- Contract row in `reject_use`: `rejected cerastes-unsupported_expression @ L76` ("an index that reads memory in a contract (M8, decisions 0060 item 1 and 0065 item 1)"). I first wrote `unsupported_annotation`; the older rule's tag is the other.
- W's lint over these and over i01, i02, i03: clean.

## Moved pair (Audit CL B1, B3, and B2)
- `negative/forall_argument_reads_moved_wrong.c`: check L35 (q moved), check L46 (moved between checks), check L57 (n assigned between checks), uninitialized L69 (second check, count never written), uninitialized L79 (loop, quantifier the FIRST clause). All first run.
- Positive neighbour: `moved_pointer` and `written_before_loop` in `forall_argument_reads_check.c`: verified.
- Planted in the emitted c23 Viper (plant/mv_*): binding and rows above the assignment -> the L35 error gone; the flag row dropped -> the L69 error gone; the loop's flag line dropped -> the L79 error gone. So each fault turns the file red.

## FOR YOU / lint-owner: the lint refuses a legal A1 program that verifies
A LOOP invariant whose count is a member of a local structure that `E` uses, `cerastes_forall(nonneg, a, x.top)`, address taken or not. Six messages: "`forall` outside decision 0061 item 11: the read at `v_x__1` names no bound variable and its
receiver is none of the admitted ones: a leaf receiver of a clause stands at a structure formal with a witness entry (record 0082 item 11)". Repro: mutator-tests3/probe/lintloop.c and lintloop_noaddr.c (with .vpr). `q->top` through a local pointer
(lintloop_ptr.c), a global, a parameter and a `check` over x.top lint clean. No test of the commit holds the form (my first positive did: its loop now reads q->top), so check.sh is not turned red by it; a fixture and the fix are lint-owner's, or a refusal/limit is yours to decide.

## Files of Commit 7 under tests/ and doc/examples
mutator-tests3/commit-files.txt (31 lines: 28 added, 1 changed (tests/README.md), 2 deleted). New files are `git add -N` in W. mutator-tests3/part.diff and report 1's "in A" statements are superseded by W.
Not run: test_run_tests.py whole (the six tree classes ran in A only), run_contracts (no new program has a `main`). check_doc_examples.py on W: OK, 700 blocks, 627 examples, 0 problems (the pages include the four examples).
Counsel calls: none.

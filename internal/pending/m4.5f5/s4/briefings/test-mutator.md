# test-mutator, M4.5f5 session 4 (Part D)

Read `build/m4.5f5/s4/briefings/common.md` first. You own `tests/`, the doc examples
(`doc/modules/ROOT/examples/`), the harness, and the `viper_mutate.py` runs. Your share of the 12 verifier runs: 6
(once the binary is frozen; one `run_tests.py` runner at a time in the session, ask first). Reports to
`build/m4.5f5/s4/test-mutator-report-<k>.md`; state file `build/m4.5f5/s4/test-mutator-state.md`.

Read: the plan's §1 ("The consumers") and §6; record 0073 (items 1 to 12, "Not built", "Listed limits");
`internal/pending/m4.5f5/planning/port.md` (the three programs, verbatim, with notes); `tests/README.md` (the header
grammar). The row's tests are `tests/memory/own_{tree,nodes,payload}_*.c` and their twins and pins in
`tests/memory/negative/`.

**Until the orchestrator says "FROZEN" you pre-register only: write files, run nothing through Silicon** (the
binary will be rebuilt once for small text fixes; no run on a build a queued fix replaces). Native compiles
(`-Wall -Wextra -Werror -U__CERASTES__`, clang and gcc, C and C++ where the mode line says so) and
`run_tests.py --check-headers` may run at any time.

## Task 1: the consumers (the plan's §6)
- **(T)** `tests/memory/own_tree_bst.c`: port.md (T), verbatim, with header lines in the style of
  `tests/memory/own_nodes_folders.c` (`expect: verified`, `native-ok`, `mode: c23, c++20`, a `Pins:` line, a
  `Pre-registered from ...` line). `own_tree_rec_bst_main.c` is Part B's partial copy; leave it.
- **(F)** and **(E)** are already filed, as `tests/memory/own_nodes_folders.c` and `own_payload_records.c` (session
  3's names; no duplicate is filed). Diff each body against port.md (F) and (E) and report every difference.
- **Twins**, about five per consumer, of the plan's kinds: a subtree (or list, or record) dropped; a recursive call
  that does not descend; a use after dispose; a record leaked; a shared child. Many exist from Parts B, C and P: for
  each consumer, list the existing twins that are of these kinds (file, kind, expected error) and write only the
  missing ones, each a copy of its consumer with ONE change, failing for one reason at one line (header: `twin:` the
  consumer, `Pins:` the row it fails, `Pre-registered from record 0073 item <n>`). Put them in
  `tests/memory/negative/` named `own_tree_bst_*`, `own_nodes_folders_*`, `own_payload_records_*`.
- Two stale header comments (re-read P note 5; comment lines, not `expect:` lines):
  `tests/memory/negative/own_payload_loop_entry_record_freed.c:4` and `own_payload_back_edge_record_freed.c:4` say the
  text "names the node" where it names the payload; correct the comment only.

## Task 2: the doc examples (about 14; each derived from an existing test, named in its header: `// Derived from
tests/memory/<file>.c.`; style of `doc/modules/ROOT/examples/tutorial/lists_*.c`: `expect:` and `mode:` lines, a
one-line description, `// tag::source[]` ... `// end::source[]`, sub-tags where listed; an `_error.c` example fails
with exactly one error; keep each short, under about 60 lines between the tags where the source allows)
Tutorial, `doc/modules/ROOT/examples/tutorial/`:
- `trees_bst.c`: (T) whole; sub-tags `struct`, `insert`, `contains`, `dispose`, `main`.
- `trees_dispose_leak_error.c`: `tree_dispose` without `tree_dispose(t->right);` (`leak`).
- `trees_dispose_no_descend_error.c`: `tree_dispose` that calls itself on `t` instead of a subtree (`termination` at
  the call).
- `trees_shared_error.c`: a function that makes a node whose two links point to the same subtree and returns it
  (`permission`, the sibling row "... point to the same node").
- `trees_folders.c`: (F) whole; sub-tags `struct`, `add`, `wrap`, `dispose`.
- `trees_records.c`: (E) whole; sub-tags `struct`, `push`, `dispose`, `shelf`.
- `trees_records_leak_error.c`: `entries_dispose` without `free(rec);` (`leak` at the end of an iteration).
Memory, `doc/modules/ROOT/examples/memory/`:
- `owning_tree.c`: a set that holds a tree, `struct set { CERASTES_OWNING struct tree *root; };`, with `tree_insert`,
  `tree_dispose`, `set_add` (`s->root = tree_insert(s->root, v);`) and `set_dispose` (`tree_dispose(s->root);
  free(s);`), under `cerastes_owns_block(s)` contracts, and a `main`.
- `owning_payload_unwritten_error.c`: an entry pushed with a record whose cells are not all written (the cell's value
  row at the hand-over).
Annotations, `doc/modules/ROOT/examples/annotations/`:
- `decreases_tree.c`: a recursive function with its instance measure WRITTEN after the parameter list,
  `CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))`, where it is needed: its `requires` holds two trees (or a
  tree and a list), so no measure is implied, and the written one picks one.
Error messages, `doc/modules/ROOT/examples/error-messages/`:
- `termination_tree_error.c` and `termination_tree_fixed.c`: a recursion over a tree that may not terminate (the text
  "the recursion through this call to `f` may not terminate: the tree `t` owns may not get smaller").
- `leak_nodes_error.c`: a folder freed while its items are still owned (the leak text for nodes of a mutual cycle).
- `permission_payload_shared_error.c`: two entries that share one record (the payload's row at the second
  hand-over).
If a listed example cannot be made from an existing test with one error at one line, say so and propose the nearest
that can; do not invent a verdict.

## Task 3 (after "FROZEN")
Run the new and changed files once each through `run_tests.py` (ask first; timed), correct a new test's `expect:`
line only under rule 11, and report: per file the verdict and seconds; **for every `_error` example and twin, its
exact output line(s)** (`build/m4.5f5/s4/frozen/cerastes verify <file>` from the example's directory, as the pages'
`console` blocks show them: `<file>:<line>: error: <category>: <text>`).

## Task 4 (after the orchestrator says "MUTATE", after Audit D)
`scripts/viper_mutate.py` on the new must-fail twins and error examples, `-j 4`, in a private `--vpr-dir` under
`build/m4.5f5/s4/mutation/`; report each new check row killed or not.

# test-mutator-b report 3 (M4.7 s3): Part B's tests are in the tree

## Outcome
78 files moved in (73, and 5 new pins), F3 done: `tests/annotations/requires_on_typedef.cpp` in,
`tests/annotations/negative/requires_on_typedef.cpp` deleted in the working tree (no `git rm`, no `git add`); the two
examples are in `doc/modules/ROOT/examples/annotations/`. `run_tests.py --check-headers`, whole tree: 11512 of 11512 [R].
No-Silicon hook (and `cerastes-fe` for the two `frontend-error` files), evaluated by `run_tests.py`'s own functions, on
copies of the 11:43 build (cerastes 35906ea0, cerastes-fe d26b365c): **26 files, 46 runs, 0 failed** [R]
(`test-mutator-b/check-rejected.py`, outputs in `test-mutator-b/hook-b/`). Silicon: not run (the box).

## Corrected predictions (new tests, question 160)
| `tests/memory/negative/fnptr_ct_` | now | reason |
|---|---|---|
| `illframed.c` | program: `early_fn` also has `ensures(r, reads(*p))`; rows L10, L13 unchanged | it took `reads(*p)` and gave nothing back, so `lifetime @ L19` was right: one file, one thing |
| `reject_seq_shape.c` | `unsupported_declaration @ L9`, `sequence @ L12` (were one `unsupported_annotation @ L11`) | refused at the typedef (record item 1), and a parameter of that shape is a sequence (0074 item 3). **Report 2's table says `unsupported_annotation` at the typedef; the binary says `unsupported_declaration`** |
| `reject_declared_through.c` | one more row, `call_without_contract @ L39`; the others moved by the header line | the binary reports the call of `only_declared`. **Report 2 says such calls are silent: they are not** |
| `tests/annotations/negative/requires_on_typedef_positions.cpp` | one more row, `frontend-warning set_but_not_used @ L23`; rows moved by one | EDG warns about the block's variable |
`static_compare.c` and `static_not_handed.c` keep their predictions (report 2 of edg-backend-b: verified in `$W`).

## New pins (audit F S1, S2), all `rejected`
| `fnptr_ct_reject_` | rows | note |
|---|---|---|
| `copy_typedef.c` | `unsupported_attribute @ L12`, `unsupported_type @ L14` | the reader's own row. K takes `int *` so that `nonnull` draws no warning |
| `copy_parameter.c` | `unsupported_attribute @ L11` | the allow-list's refusal, not the reader's |
| `member.cpp` | `unsupported_declaration @ L12` and `@ L15` | L12 is the old refusal of a class with a member function (M7); L15 is the reader's |
| `composite.c` | `annotation_mismatch @ L15` | no call: it added a `call_without_contract` |
| `inline_namespace.cpp` | `unsupported_declaration @ L14` | S2; my other pins lacked it |
Settled by the hook against my first guess: `member.cpp`'s second row, and the two program changes above.

## For the orchestrator
1. `reject_declared_through`: I pinned what the binary does. If a silent call is wanted, that is edg-backend's change and
   the L39 row comes out. [R] `callee_for_call` reports `call_without_contract` before anything looks at the null `fns_` entry [I for the last part].
2. Message, not soundness [R]: `member.cpp`'s L15 text says "declared through the contract type `int (int)`", not `limit_fn`.
3. Two behaviours of the reader have no test in the set [R: grep]: `check_attribute` on a type's clauses (a side effect or
   `cerastes_old` in K's `requires`), and `cerastes_forall` in K's contract (the case `same_bound_ids` exists for). I can
   write both (two rejects, one positive with its twin) if you want them before the snapshot.

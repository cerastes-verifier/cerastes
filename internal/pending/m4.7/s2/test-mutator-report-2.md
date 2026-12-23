# test-mutator report 2 (M4.7 session 2): the three messages after report 1

## Outcome
Item 8's first two bullets and the fences are pinned and **match on the current build**: 38 of 40 runs; the other 2 were
one pin of mine whose expectation was wrong, now out of the tree. With the earlier repairs (38 of 38) nothing of mine
is open. 187 `fnptr_*` files in the tree (46 positives). [R] (`build/m4.7/s2/test-mutator/vrun.py -j 2`; binary
20:50:30 local for the item-8 batch, unchanged during it.)

The item-8 and fence expectations were written from the rule before any run; I then ran them myself (my 2-run share).
Their hashes before the run are in `build/m4.7/s2/test-mutator/item8-prerun.sha256` and held after it. Not run by me:
the other `fnptr_*` files and the S62 fixtures.

## A. Item 8 (question 723)

### A1. Written tests with an escaped function that owns or reaches a `static` local [R: grep of every `fnptr_*` file]
Only 4 files hold a `static` local, not about ten (the other `static` words are file-scope objects and functions). No
expectation changes.

| Test | Escaped owner or reacher | Expectation, and why it still follows |
|---|---|---|
| `fnptr_impl_implicit_atoms` | `counted` (converted, external); `run`, `use` reach it through the pointer | verified: nothing checks `n`, one call per statement |
| `negative/fnptr_impl_implicit_atoms_unknown` | the same | `check`: the result of the plain type is unknown anyway |
| `negative/fnptr_impl_static_local_needs` | `counted` | `function-type:precondition`: the dispatcher holds the atom, only the value `requires` fails |
| `negative/fnptr_reject_object_pointer_static_local` | `use` | rejected at the declaration, before the rule |

The first three match on the current build.

### A2. New tests (all match)
| Test | Expected | Twin |
|---|---|---|
| `negative/fnptr_static_escaped` (the advisor's program) | `check` | `fnptr_static_internal` |
| `fnptr_static_internal` (`static` owner, reached only from `main`) | verified | |
| `negative/fnptr_static_reached` (the whole set: an exported caller) | `check` | `fnptr_static_internal` |
| `fnptr_static_other_caller` (a caller through the type, not the owner; and its caller) | verified | |
| `negative/fnptr_static_other_caller_no_null` | `null-dereference` | `fnptr_static_other_caller` |
| `fnptr_static_two_calls` (two statements) | verified | |
| `negative/fnptr_static_two_calls_unsequenced` | `unsequenced` | `fnptr_static_two_calls` |
| `fnptr_static_unnamed.cpp` (unnamed namespace) | verified | |
| `negative/fnptr_static_extern_c.cpp` | `check` | `fnptr_static_unnamed.cpp` |

`p(x)` beside `g(x)` is **an error (`unsequenced`), not a rejection**: record 0041 item 12 and 0039 item 4 (two memory
calls on one cell). The expression is `p(x) < g(x)`, not `+`, so that no overflow row adds a second error.

## B. The fences (all match; each `rejected cerastes-unsupported_type`, both modes, twin `fnptr_pass_through`)

| Pin | Form | Opened by |
|---|---|---|
| `fnptr_fence_bodiless_parameter.c` | parameter of a function without a body | Part X |
| `fnptr_fence_bodiless_result.c` | result of a function without a body | Part X (Part R if X leaves results to it) |
| `fnptr_fence_global.c` | global | Part C |
| `fnptr_fence_static_local.c` | `static` local | Part C |
| `reject_struct_function_pointer_member.c` (existing, `unsupported_declaration`) | structure member | Part C (F4) |
| `fnptr_fence_pointer_to_pointer.c` | `int (**pp)(int)` | Part C |
| `fnptr_fence_address_taken.c` | `&p` of a local | Part C |
| `fnptr_fence_result.c` | result of a function with a body | Part R |
| `fnptr_fence_array.c` | array element | Part R |
| `fnptr_reject_higher_order_{parameter,result}.c` (already there) | a function type's own parameter or result | none in this row (M8) |

Also flips at Part C: the L17 line of `forall_reject_form_pointer_global.c` (F4, question 718).

**`fnptr_reject_block_extern.c` is not in the tree.** A block-scope `extern` with no definition in the unit is refused
for every type (`unsupported_declaration`, decision 0012), beside the pointer's `unsupported_type`: two reasons, and I
had expected only the second. Part C would lift only one of them. It is kept in `build/m4.7/s2/part-c-tests/`, whose
Part C pair now uses a file-scope pointer with external linkage (not run).

**Found on the way, not M4.7's (base binary) [R]:** `static int g;` redeclared by a block-scope `extern int g;` is
rejected "a static local variable is not supported", which names the wrong thing. It is fail closed.

## C. Corrections after the edg-backend's first run (question 160)
I agree with all five of its points. The program was wrong (expectation unchanged):

| Test | Reason | Repair |
|---|---|---|
| `fnptr_frame_memory`, `fnptr_impl_plain`, `fnptr_impl_array_parameter` | `(void)p` of an unowned pointer is `lifetime`, on the base too | unnamed parameter |
| `negative/fnptr_impl_array_parameter_needs` | the same: a second error | `(void)a` removed; the line moves with it |
| `fnptr_impl_returns_pointer` | `return p`, `r == NULL` are `lifetime` | implementers return `NULL` and `&cell`; converted, not called; `Pins:` says so |
| `fnptr_impl_declared_only` | item 4 wants a contract | an `ensures` |
| `fnptr_while_condition`, `_after` | no measure | counter with invariant and `decreases`; `drain` returns it |
| `fnptr_impl_requires_global`, `_unmet` | C++ refuses a `const` object in `?:` | `if` statement |

The expectation was wrong: `negative/fnptr_reject_pure_parameter` is reported at the application, not the declaration,
as on the base for a `float` and an incomplete-struct parameter.

New pins: `fnptr_reject_designator_string` (`unsupported_expression`), `fnptr_conditional_compatible` with `_needs`
(`function-type:precondition`), `fnptr_const_folded` with `_wrong` (`check`).

**Audit or doc note:** a caller cannot use an object-pointer result through a plain function type at all. On the base,
any use of the pointer result of a function without a contract is `lifetime`, even `(void)none(0);`.

## D. Report 1's four follow-ups
1. `examples/error-messages/function_type_{error,fixed}.c` written and verified as expected; `check_doc_examples.py`'s
   hint says `function-type:<row category>`; rule h already counted it, a self-test added. The five earlier self-test
   failures pass. `check_doc_examples.py`: 0 problems now.
   The page's console block (`@@CONSOLE@@` when I looked):
   ```
   function_type_error.c:20: error: function-type: `half` does not satisfy `int (int)`: [precondition] the precondition of `half` may not hold
   function_type_error.c:8: note: this is the requirement of `half`
   ```
2. `negative/fnptr_reject_cast_value.c` restored; matches.
3. `fnptr_reject_block_extern.c`: see B.
4. **For the notes (proposal, not built).** A test cannot expect two rows of one implementer at one conversion that
   have the same category and the same text (two `requires` clauses both print "the precondition of `f` may not
   hold"). The driver prints both because their notes differ (its dedup key is the error line plus the note, end of
   `map_errors` in `src/driver/report.cpp`), and the harness fails "an error is printed twice"
   (`parse_verify_output` keeps the error line only). Keying that check on the error line plus its notes would match
   the driver. It applies to direct calls today too. No test needs it.

## Checks [R]
`run_tests.py --check-headers` 11160 of 11160; `cross_file_problems()` 0; the positives compile with the ordinary
compilers (225 compiles of the `.c` files, 2 of the `.cpp`, 0 failures); front end only on the `fnptr_*` files, no
unlisted diagnostic. The whole `test_run_tests.py` was not re-run after report 1's edits (the affected classes were).
No process of mine is left.

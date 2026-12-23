# test-mutator-b report 2 (M4.7 s2): tests for Audit A's F1 and its untested points; ready for the frozen run

## Outcome
[R] 19 new files, all match (c23 and c++20 where both apply): 34 runs by `build/cerastes verify` (binary of 22:11 EST,
unchanged during the runs; `vrun.py -j 2`), then 4 reruns of one repaired pair (`test-mutator-b/f1-run.log`,
`f1-run-2.log`). The 9 new positives compile with the ordinary compilers (37 compiles, 0 failures); `--check-headers`
11186 of 11186; `cross_file_problems()` empty. 213 `fnptr_*` files now.
Not run through `run_tests.py` yet (the frozen run does that, `native-ok` included).

## A. F1: `static` local arrays (10 files; record 0076 item 8)
`fnptr_static_array{,_char,_struct,_2d}.c` (verified: after the call through the pointer the owner writes the element
again and checks it) each with `negative/*_checked.c` (`error check`: the value written before the call).
`fnptr_static_array_implementer.c` (the owner is the implementer) with `negative/*_needs.c`
(`function-type:precondition`: the dispatcher's entry stays feasible with the array atom in it).

## B. Audit A's "nothing found" points that no test held (9 files, limit 10)
| Test under `tests/memory/` | Expected | Point |
|---|---|---|
| `fnptr_impl_shared_static.c`, `negative/*_needs.c` | verified / `function-type:precondition` | three implementers and callers share one `static` local: the atoms are a set, or the proof is vacuous |
| `fnptr_impl_defined_later.c`, `negative/*_needs.c` | verified / `function-type:precondition` | implementer defined after its conversion; the contract on the definition alone |
| `negative/fnptr_reject_recursion_check_site.c` | `rejected function_pointer_recursion` | the only conversion closing the cycle is in a `check` |
| `negative/fnptr_reject_redeclared_enum.c` (c23) | `rejected annotation_mismatch` | two declarations, enumeration against its integer type |
| `fnptr_equal_designator_two_names.cpp`, `negative/` same name | verified / `error check` | one function, one number: two `extern "C"` declarations, a using-declaration |
| `negative/fnptr_static_namespace.cpp` (twin `fnptr_static_unnamed.cpp`) | `error check` | owner behind a helper in a named namespace |

Conversions held only by a contract were already covered (`fnptr_site_{requires,ensures,check,invariant}`).

## One correction of mine (question 160)
[R] `fnptr_static_array_implementer_needs.c` first drew an extra `overflow` (I added to an unknown result). The program
now returns `p(x)`; the expectation is unchanged.

No decision needed. No process of mine is left.

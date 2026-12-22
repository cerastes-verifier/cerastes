# test-mutator-d report 2: the `get_put` limit (05:2xZ 22 Dec)

## Outcome
[R] Done; 61 tests in the tree (`test-mutator-d/files.txt`, `prerun.sha256`; report 1's hashes in
`prerun.report1.sha256`). 244 gcc/clang compiles 0 failures, headers 11349 of 11349, cross-file problems 0. Waiting for
the frozen build.

## Question 160 (an expectation corrected from `verified`, before any run of the file)
`static_local_ext_get_put` as report 1 had it (`put` takes `owns(*p)` for good) is correct C but is reported
`permission` at the closing brace of `use`: after a call consumes an object, the prover cannot tell its block from that
of the held `static` local. A false alarm older than M4.7, fail closed; home M4.8. [R] the same program written with a
file-scope global, on frozen Commit 1: `e03g.c:19: error: permission: returns without owning `n`, which its contract
promises` (`edg-backend-c/r2/e03g.c`, run by me).
- `memory/negative/static_local_ext_get_put_consumed.c` (new): that program, `error permission @ L30` (the closing
  brace), `Pins:` says it is a false alarm and the home.
- `memory/static_local_ext_get_put.c`: `put` now gives the atom back (`owns(*p)` in both clauses): `verified`.
  [R] its analogue with a written global verifies on frozen Commit 1 (`test-mutator-d/probe/gp_back.c`).
- `memory/negative/static_local_ext_get_put_handed_out.c`: the positive plus the wrapper: `permission` at `put(p)`.

## Also probed (analogues, old builds; no test file run) [R]
The other new positives that consume something beside a held `static` local do not show the limit: `free(*p)` beside a
global `int*` verifies on c1; `free(p->data)` beside an owning `static` structure of another type and `free(c)` beside
`int** get()` verify on x1 (`probe/hb.c`, `own_x1.c`, `ownp_x1.c`).

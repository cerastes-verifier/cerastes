# test-mutator-l3 report 4 (M4.5f3 s4: a cell read in a lemma call's argument)
Written 2026-12-14 ~17:20 UTC. Binary `build/cerastes` = frozen/l2b. [R] = run this session.

## Outcome: 6 files, all as the orchestrator predicted; no finding
Each probed first on `build/cerastes` one at a time (both modes), then ONE `run_tests.py -j 3` over the six: **40 passed, 0 failed, native-ok clang 12 / GCC 12** [R]; `--check-headers` 9192 of 9192 ok [R]. Generator `build/m4.5f3/s4/test-mutator-l3/gen_l3c.py`, drafts in `drafts3/`. No expect line needed a correction after the probes; one body fix before them: the parameter `p` is unused natively (the ghost call is erased), so it is `[[maybe_unused]] int* p` (native-ok `-Werror`).
| file (tests/memory/) | shape | verdict |
|---|---|---|
| `lemma_call_cell_argument.c` | `CERASTES_GHOST(lem(*p))` over `requires cerastes_owns(*p) && *p >= 0` (c1.c) | verified, native-ok |
| `lemma_call_array_element_argument.c` | `int a[2] = {1, 2}; CERASTES_GHOST(lem(a[0]))` (c2.c) | verified, native-ok |
| `negative/lemma_call_cell_argument_not_held.c` | `requires p != NULL` only (ensures `p != NULL`, so one error) | `error permission` at the ghost statement |
| `negative/lemma_call_cell_argument_precondition.c` | `requires cerastes_owns(*p)` without `*p >= 0` (c3.c) | `error precondition` at the ghost statement |
| `negative/lemma_call_cell_argument_uninitialized.c` | `malloc`'d cell read (c4.c, with a `(int*)` cast so it is C and C++) | `error uninitialized` at the ghost statement |
| `negative/lemma_call_array_element_argument_precondition.c` | array element -1 (extra twin for c2) | `error precondition` at the ghost statement |
Twins: the three cell twins have `lemma_call_cell_argument.c` as `twin:`; the array twin has `lemma_call_array_element_argument.c`. The positives' headers name their twins. Not run: the lint on these (the lint-owner's). No process of mine is running; nothing committed.

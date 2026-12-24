# edg-backend-c report 2 (S13 session 1): question 1212 built; no second regression found (times UTC 2026-12-24, to 18:01Z)

## Patches [R]
- `S/edg-backend-c/part-v-lemma.patch`: `src/backend/encode.cpp` only, against `refs/tmp/s13-s1-v2` (`git apply --check` on `v2-wt` passes; not on W, which has no Part V yet). New `holder_chain_opens()`: `cx_.loop_stack.empty() && !(cx_.fn != nullptr && cx_.fn->lemma)`, used once, in `inserted_unfolds` (the loop condition that stood there moved into it; `switch_unfolds`' own loop filter is unchanged). `format.sh --check`: 159 files conform; builds in `S/edg-backend-c/wt`.
- `S/edg-backend-c/encoding-v.patch`: the lemma bullet rewritten (question 1212); `git -C W apply --check` passes on W's present file. Its lint bullet still wants a re-read against the landed lint.

## Proof [R]
- `lemma_holder.c` on `frozen/base` in Silicon (C23, one run through memrun): **verified** (exit 0). So F1 was a real regression.
- With the patch: `lemma_holder.c` and a second lemma (`if` and a local reading `s->head->value`, a lemma call with it as argument, called by `CERASTES_GHOST`) are accepted and their Viper is the base's, byte for byte, C23 and C++20.
- The 255 test and doc files with a lemma, regenerated with the patched build (hook): 208 `.vpr`, all identical to `S/v2/vpr`.
- Not run: the VIR self-test (the change is in the reader), any suite run.

## The hunt: base against the patched build, regeneration hook, no Silicon [R]
`S/edg-backend-c/probe2/` (programs), `compare.sh`, `out2/`. **No program that the base accepts is refused.** Accepted by both, the Viper differing only by the guarded `if` blocks (and, in one `switch`, by a case label's number, consistently):
| Item | Program | Viper |
|---|---|---|
| 2 | holder chain under `reads` atoms, or `owns` of the node's `int`; loop beside the chain; `do {} while (0)`; `static` local; string literal; lemma call; ghost statements and `check`; `goto` | guarded `if` before each statement |
| 2 | the chain inside a loop; `switch` over a node held by atoms inside a loop | identical to the base |
| 3 | `main` with a global `int` and a heap holder | guarded `if` before each statement, `free(s->head)` included |
| 4 | `const struct stack *`, `struct stack *const`, a `const` local copy | guarded `if` |
| 5 | C++ `inline` | guarded `if` |
| 6 | `switch (n->value)` with `n` by `reads` atoms, nested, in `do {} while (0)`, after `goto`; over a `malloc`ed node | guarded `if` before the `switch`, refused nowhere |
| 7 | callee with the chain, called from a loop | the callee's alone |
| extra | two declarators, the second reading through the first | the guard stands behind the first's assignment |
Refused by both, with the same first error (so not reachable by Part V): a `pure` function or getter over a holder (struct pointer parameter); a predicate over a holder; `owns` of a node; a global holder; `restrict`; a string literal for a single-cell atom; C++ `constexpr`, member functions, constructors, references, `switch` with a declaration; my two marker programs (`uninit`, `owning`).
- **Not compared: Silicon's verdicts** on the changed Viper (the hook runs none). The `if` is guarded on permissions, as the corpus' four T-V programs show it; a probe set of the rows "guarded `if`" in Silicon would be 1 run each if you want it.

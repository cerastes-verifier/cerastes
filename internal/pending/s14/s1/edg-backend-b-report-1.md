# edg-backend-b report 1: Step 1, the reader of `CERASTES_KEEPS` behind a refusal (2026-12-25)

Outcome: built and run in my side tree `S/edg-backend-b-wt` (HEAD 97d618213d + il-analyst-v-b's `iface.patch` + mine). Nothing in W's `src/`, `include/`, `scripts/`, `internal/` is touched. `S` = `build/s14/s1`. [R] = read or run by me; [I] = inferred.

## The patches (each `patch -p1 --dry-run -d W` clean on today's W) [R]
| File | Owner | Holds |
|---|---|---|
| `S/edg-backend-b/reader.patch` | mine | `register_attributes.cpp` (`keeps`, `(?Xb,Xb)`), `annotation_il.h`, `annotation_checks.cpp` (loop names, protected names, the `typeof` excusal), `il_query.cpp`, `encode.cpp`, `edg_args.cpp`, `include/cerastes.h`, `cerastes_run.h` |
| `S/edg-backend-b/keeps-vir.patch` | il-analyst-v-b (`vir.h`, applies on top of `iface.patch`) | `vir::KeepsClause {when, then, ghosts, whole, loc}`, `std::optional<KeepsClause> Stmt::keeps`. The encoder of this session never attaches it (the loop is not built). His backstop: `check_program` refuses a loop that has `keeps`. **The reader needs the struct: reader.patch does not build without it** |
| `S/edg-backend-b/test_run_contracts.patch` | test-mutator (`scripts/`, not mine) | one line in `ALL_USES`: without it `test_run_contracts.py` fails (`test_the_program_uses_every_name`: the two new header names) [R]; with it 71 tests OK. It goes into the same commit as the headers |
| `S/edg-backend-b/encoding-keeps.patch` | mine | one new section at the end of `internal/encoding.md` |

## What the reader accepts (positive identification)
- At most one `keeps` a loop; `while`/`for`; exactly one instance `P(v)` in the invariants; `v` an unmarked, not address-taken pointer variable; `P` a user's nullable predicate with one link to itself. The walk's assignments and calls are NOT checked (Part F).
- Each condition: applications of single-instance getters of `P` over `v`; parts with no application, of allowed node kinds only (no read of memory, no `pure` call, no quantifier), of integer/`bool`/sequence type, each a ghost unless a `Const`; between applications only Unary, Binary, Cond, Convert, ToBool, BoolToInt, ReportAt and sequence operations; `cerastes_whole(g(v))` in `then` only.
- Then ONE refusal (`unsupported_annotation`) and the loop is not built. The texts: `S/edg-backend-b/keeps-forms.md` (for the test-mutator).

## Runs [R]
- Build of `cerastes`, `cerastes-fe`, `cerastes-vir-selftest` in the side tree: clean under `-Wall -Wextra -Werror`; `format.sh --check`: 163 files conform.
- 41 probe programs (`S/edg-backend-b/probes/`, `results.txt`), no-Silicon hook: each gives the text the forms list names. `whole_pure` (the call in an unapplied, uncontracted `pure` function) is not refused: such a body is never read (0062), as for `cerastes_old_value` [I].
- Viper of 718 tests that use `cerastes_old_value`, `nodes_count` or a `decreases` over a getter: 1090 `.vpr`/`.map` files, byte-equal to `frozen/base0`'s binary (0 differences). Not the whole corpus.
- `gcc-16 -std=c23`, `g++-16 -std=c++20`, and `-std=c++26 -fcontracts -DCERASTES_RUN_CONTRACTS=2` compile a program that uses both names. `test_run_contracts.py`: OK with the patch.
- Not run: rejection corpus, `run_tests.py`, self-tests, any Silicon.

## For the orchestrator
- **Part F (lowering), observed while reading** [I]: a ghost is each maximal getter-free part, so in `x != 0 && 100 / x > g(v)` the part `100 / x` is evaluated on its own and loses the guard of `&&`: a false alarm (fail closed). Same for `||` and `?:`. It wants a sentence in record item 11 or a pin in session 2.
- EDG accepts `keeps(a)` although the signature asks for two or none [R]; the reader refuses it (`unsupported_expression`).
- Someone had applied `iface.patch` to my side tree (19:22 local) before I did; identical to the patch, so nothing changed [R].

## Counsel calls
None.

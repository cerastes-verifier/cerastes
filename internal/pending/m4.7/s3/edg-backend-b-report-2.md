# edg-backend-b report 2 (M4.7 s3, Part B): fences done, applied to `$W`, built

## Outcome
The diff is in `$W` (on 8d1a8f55, after "moved"), and `cmake --build $W/build/cmake` under `build.lock` gave no error or warning. [R] With that binary the 378 Viper files of the existing `fnptr_*` tests are identical to the pre-patch `$W` binary's. Audit F's S1 and S2 are built in. Nothing is committed; no `run_tests.py`, self-test or `format.sh --check` run.

Files of mine in the diff (`edg-backend-b/partb.patch`): `src/backend/{encode.cpp,annotation_il.h,annotation_checks.cpp,register_attributes.cpp}`, `internal/encoding.md` (new paragraph "Contract types").

## Refusals, for the must-fail tests [R]
| Form | Diagnostic, where |
|---|---|
| a function, `main` too, declared through K by any declaration (also through `typedef K U;`) | `unsupported_declaration` at that declaration; calls of it are silent |
| contract on a typedef of `cerastes_seq`'s shape | `unsupported_annotation` at the typedef, then the `sequence` error at each use |
| `cerastes_string`, `_owns_string`, `_strlen` in K's contract | `unsupported_annotation` at the clause |
| predicate instance in K's contract | `unsupported_annotation` at the instance |
| marker or `owning` on K's parameter; function pointer as parameter or result; variadic; `noreturn` | `unsupported_type` at each use (at the typedef if unused) |
| two function types mixed (all sites, arms, `==`, contracts) | `unsupported_expression`, names both |
| 735 (C++) | `unsupported_declaration` at the later typedef or alias, used or not |

**S1.** K is taken only from the typedef that wrote the list; every other entry with a list is refused. Forms:
- `typedef K NF __attribute__((nonnull)); NF *p;`: `unsupported_attribute` at the typedef and `unsupported_type` "carries a contract no typedef of this unit wrote for it" at the use. **This is the reader's own row: give it a test.**
- `K *p __attribute__((noreturn|const|nonnull|alloc_size))` on a parameter: `unsupported_attribute` (the allow-list already refuses every copy-making attribute).
- a local `K *l __attribute__((warn_unused_result))`: `unsupported_type` "the declaration and the front end read differently"; on a parameter the front end ignores it (warning) and K is read.
- `struct S { int a; K mf; };` (C++): the class is refused.
- composites (`void f(F *p); void f(G *p);`, results, plain/contract in either order): `annotation_mismatch` at the second.

**S2.** Both new routes are refused by 735's rule (two using-declarations in one scope; inline namespace and parent), and an alias-declaration of the name counts.

## Unused contract types
As a declared-only function nothing calls: the signature is checked; the contract is read (and so checked for well-formedness) only where a parameter reaches a structure or the result is one, or the contract names a block atom. The annotation checks run always.

## Test-mutator's files (Silicon, one run at a time, the m4.7-edg binary) [R]
c23: 43 as predicted, 3 differ. c++20: the 6 `.cpp` verdict files and 14 of 16 `.c` positives as predicted. Every `rejected` file matched through the hook but `reject_seq_shape` (below). `.c` must-fail files were not run in c++20.
- `static_compare`: `check @ L17` in m4.7-edg; **verified in `$W`** (il-analyst's 737).
- `static_not_handed`: no verdict in 300 s in m4.7-edg (both modes); **verified in `$W`** (c23).
- `illframed`: one more error, `lifetime @ L19`. Correct: `early_fn` takes `reads(*p)` and gives nothing back, as a declared-only function would. The test needs the `ensures` or the line.
- `reject_seq_shape` predicts `unsupported_annotation @ L11` (the use); the report is at L8 (the typedef), L11 is `cerastes-sequence`. The test's lines need changing (a new test, not an existing `expect:`).

## Open, not mine
**The lint refuses a correct dispatcher** of a contract type with an array parameter: "`f` is not called on the dispatcher's own arguments, each in its place" (4 rows; the lowering passes `t__N := v_a` temporaries with the lent amount). Probes `edg-backend-b/t/{p1,sh}.c`, output `w_p1.vpr`, `w_sh.vpr`; `$W`'s lint, 4 problems in 3 files. For lint-owner. [R]

Report 1 has the list of "has this function a body?" places and the sizing of `cerastes_string` and C++ `auto`.

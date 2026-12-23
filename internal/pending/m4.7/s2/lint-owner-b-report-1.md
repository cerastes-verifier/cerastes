# lint-owner-b report 1 (M4.7 session 2, Part A), written 2026-12-22 about 03:55Z

## Outcome
L1, L2 (including auditor-report-2 section 4) and the L3 comment are in the lint. **One thing blocks Commit 1's check.sh:
the lint over the VIR self-test fails on 14 contract-type cases until `src/vir/lower.cpp` marks them** (not my file; the
request is also in `interface-notes.md`). One L2 shape is not covered (limit below). Neither finding, and nothing found
here, is a wrong verification by the tool.

## Decision needed: the mark in lower.cpp [R]
Self-test cases with `FnType::contracted` carry the type's own clauses, and the emitted text does not say which types
are contract types, so the lint cannot tell them from a plain type with a stronger contract. At `src/vir/lower.cpp:33606`
and `:33610` (lines as of 03:54Z), write `C/C++ contract type \`` instead of `C/C++ function type \`` when
`f.fn_dispatch->contracted` / `f.fn_ext->contracted`. Plain types are unchanged, so no test program's Viper changes.
Then rebuild `cerastes-vir-selftest` and lint its `fnptr_*.vpr`.
- Proof that the mark is enough [R]: the 26 `fnptr_*` self-test files of `frozen/a2` give 31 problems unmarked, all in 14
  contract-type cases; with the mark added by a script to the refused methods and their partners, `26 files clean`.
- Proof that it is not there yet [R]: `grep -c "contract type" src/vir/lower.cpp` = 0 at 03:54Z.
- `testdata/q76_fnptr/fnptr_two_types.vpr` (the first lint-owner's emitted fixture, a contract type) has its comments
  hand-changed to the new spelling.

## What the rules are now [R: `scripts/lint_viper.py`]
- **L1** (`fnptr_comparisons`, joined to a fixpoint in `lint_fnptr_values`): where one side of `==`/`!=` is a pointer, the
  other side's variables are too (arms of `?:` and `old(..)` included) and its literals are checked.
- **L2** (`lint_fnptr_contract`), for every type not marked as a contract type: header lines are only
  `requires`/`ensures`/`decreases`; each clause is the type's range or well-formedness of a formal or `res`, block and
  amount facts, or a `static` local's implicit atom; an `ensures` is the result's own or a `requires` clause again.
  - Ranges come from the implementers' own type ranges at that position, else from the spelled builtin type, else any
    integer or bit-field range.
  - A clause naming a global block must stand, amounts aside, in some C function's `requires` (the owner's atom).
  - `own_clauses` is the named place for Part B's K clauses.
- **L3:** a comment in `lint_fnptr_values`; `check.cpp` is the guard.
- **Two lint false positives fixed**, both on valid programs: a by-value structure with a pointer member, or with an array
  member, in a function type's parameter was refused by the dispatcher-body rule.
- **Mutation class** `fnptr-contract-stronger` in `lint_mutate.py`. L1 is covered by `fnptr-branch-dropped` on the new
  fixture `fnptr_compare`.

## Not covered (stated in the module docstring, pinned by a test) [R]
For a type with **no implementer in the unit** whose parameter or result is an **enumeration or a structure**, another
integer or bit-field range stated by both methods lints clean (`enum e (void)`, `res <= 1` for `res <= 7`): the file states
that range nowhere else. A typedef is covered: it is spelled as its builtin type (`long (long)`).

## The auditor's mutants [R] (programs and mutants in `lint-owner-b/am/`, emitted by `frozen/a2`)
| Mutant | Lint |
|---|---|
| `requires(p == needs)`, `needs`'s branch dropped | refused |
| folded `const` local, branch dropped | refused |
| `a14/eqflow_dropped`, `m2_both_ensures`, `m2c_both_narrow` | refused; honest files clean |
| enum result with an implementer narrowed to [0,1] | refused |
| `long` through a typedef, no implementer, narrowed | refused |
| `static` enum array beside it, narrowed | refused |
| enum result with NO implementer narrowed | **clean (the limit above)** |

Silicon was not run by me on any mutant.

## Proofs
| Run | Result |
|---|---|
| `test_lint_mutate.py` (whole) | 108 OK |
| `test_viper_tokens.py`, corpus = `frozen/a2` self-test + regeneration + fixtures | 121 OK, the corpus test ran |
| `test_lint_viper.py`, `Fnptr*` classes | 46 OK |
| `test_lint_viper.py`, whole, 5 shards (the final files) | 2597 ran, 0 failures, 0 errors, 0 skipped (finished 04:05Z) |
| lint over the `fnptr_*`/`function_type` tests regenerated with `frozen/a2` | 282 files clean |
| lint over the `frozen/a2` self-test `fnptr_*` files, mark simulated | 26 clean (unmarked: fails, above) |
| lint over the WHOLE self-test output, final lint | **not run**; only the `fnptr_*` files (every change is inside the `fnptr` functions) |

## Seen, not mine, not touched [R]
The lint already refuses some valid units with no function pointer (HEAD's lint too): a `const` array beside many
`static` locals (`lint-owner-b/probes/statics_nofn.vpr`, record 0075 rules: "`len(GB_tab__0()) == ?`"), and a `static`
structure that holds a structure with an array member (record 0059 rows; `probes/deep.vpr`).

## Files (under `scripts/`)
`lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `testdata/q76_fnptr/` (6 new emitted
`.vpr` + `.map`; `fnptr_two_types.vpr` comments). `viper_tokens/` unchanged.

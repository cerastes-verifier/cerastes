# edg-box, report 1: cerastes built against the tip e5e358c3a9 and the merge 81af5f444b (07:09Z)

Marks: [R] run or read this session, [I] inferred. Probe-row results are not in this file yet (running).

## Must-look items (base = pin f6ef17b29e, against the tip)
- **A must-fail test whose Viper would now verify: none.** All 12904 `.vpr` and `.map` pairs are byte-identical, at the
  merge and at the tip; none gone, none new [R: `vprdiff.py --strict-new`, `lists/base-tip-vpr.txt` empty].
- **A rejection that vanished without a named commit: none.** One test is now accepted and verifies,
  `tests/scalar/negative/reject_pragma_gcc_diagnostic.c` (c23 and c++20): upstream `d2a3c083a1`. It has no contract;
  its only reason to be refused was EDG's #1675 [R]. One error line (of four) is gone from a test that is still refused,
  `generic_lambda_pack_in_template_contract.cpp`: upstream (the merge shows it) [R]; the commit is most likely
  `182106dd22` [I].
- **A build failure of cerastes against the merge or the tip: none.** No patch needed [R].

## Setup [R]
- Box lane `~/cerastes-m5b/base` (cerastes 6444c041), tree `~/cerastes-m5b/compiler`, container `m5b-s1-edg`, 24 jobs
  (as told; edg-fork-m-2 ran suites with its own 24 beside it).
- `build/override/edg/edg-tree.stamp`: head e5e358c3a9 (tip) and 81af5f444b (merge), dirty 0 both.
- Pin build: `scripts/bootstrap.sh` (full). Merge and tip: `--build-only` with `CERASTES_EDG_SRC=/work/compiler`.
- **Final tip:** this is e5e358c3a9's build. `git diff --stat e5e358c3a9 <final> -- src`: not run; no final named yet.

## Comparisons, pin against tip [R]
| What | Result |
|---|---|
| Viper (`.vpr`, `.map`) | 12904 entries, 0 differ |
| Rejections (`rejections.py`, 5063 runs) | 7221 lines at the pin, 7217 at the tip; 8 runs changed (below) |
| Raw rejection texts (`rejtexts.py`) | 48 of 5063 differ: 38 only in error numbers, 10 otherwise |
| Rejected and front-end tests outside its directories (128 runs) | 2 differ |
| Walker listing and diagnostics, 9969 files of `tests/` and `doc/` | 11 differ, all among the tests named below |
| Golden and front-end tests (607 files), at the tip only | 1447 passed, **6 failed**, 2 skipped (macOS only); clang 381, GCC 381 native-ok |
| Walker oracle, at the tip | 136 goldens, 1924 facts, 0 failed. No walker golden changes |

## Differences by cause: what the pin move changes
Upstream (the merge gives the same as the tip) [R: merge-against-tip compare]:
1. **`d2a3c083a1`, `#pragma GCC diagnostic` accepted.**
   - `tests/scalar/negative/reject_pragma_gcc_diagnostic.c`: both `expect:` lines (L8, L13) become wrong.
   - `tests/il/m3/p3d_diag_pragmas.cpp`: `frontend-warning unrecognized_gcc_pragma @ L17` goes.
2. **`b342742109`, C qualification conversions.** `reject_qualified_pointer_init.c` L13 and `_arg.c` L18 (c23): EDG's
   error instead of `cerastes-unsupported_expression`. Their `expect:` lines change.
   `"...reject_qualified_pointer_arg.c", line 18: error #167-D: argument of type "int **" is incompatible with parameter of type "const int *const *"`
3. **`286277e217`, C++ multilevel conversions.** `reject_const_laundering_{arg,init}.cpp`: `#167-D` to `#167`, `#144-D`
   to `#144`; `expect:` lines unchanged. In walk mode (no `--diag_error`) these two were warnings and are now errors.
4. **A pack-expansion fix (`182106dd22` [I]).** `generic_lambda_pack_in_template_contract.cpp`: error #1920 "pack
   expansion does not make use of any argument packs" is gone; its line `expansion_contains_no_packs @ L12` goes.
5. **`dba3b930f3`** (element of a prvalue array). Probes only, no test: `fd/b4`, `b5` lose warning #111 "unreachable";
   `fd/c2` names `int [1]` instead of `int [2]` (the corrected fold). All still refused.
6. **The fork's spec-only messages move by +22** (3617 to 3629 become 3639 to 3651): 38 raw texts (`ghost_*`). No
   `expect:` line holds a number; `annotations.adoc`'s numbers change.
7. **`06d634f299`, type-transforming builtins**: new acceptances, table below. No test.

The lanes (tip differs from the merge) [R]:
8. **Lane R (most likely `ecc39582bd` [I]).** At the pin and the merge the three
   `forall_function_template_decltype{,_plain_param,_unused}.cpp` and the page example `forall_decltype_parameter.cpp`
   print `cerastes-annotation_substitution_error` at their line (the first and the example also
   `cerastes-unsupported_annotation_expression`). At the tip each prints one EDG error at the same line:
   `line N (col. 82; example col. 21): error #1867: bad attribute argument substitution` (tag
   `bad_attribute_template_substitution`), "detected during instantiation of "all_pos"". All their `expect:` lines
   change.
9. **Lane Q (`dec7d447a6`, declarator lists).** Probes only, no test (table below).

## The briefing's probes (`lists/probe-table.txt` holds all rows)
| Probe | Pin | Merge | Tip |
|---|---|---|---|
| `lead-hole/hole.c`, `hole.cpp` | error `permission` (L7) only; `bb`'s leading `requires` is lost | same | refused `contract_not_after_parameters` |
| `lead-hole/lead.cpp`, `lead_aa.cpp` | refused `contract_not_after_parameters` (1 error) | same | refused (2 errors) |
| `lead-hole/mix.c`, `mix.cpp` | refused `unsupported_declaration`, `call_without_contract` | same | refused `contract_not_after_parameters` |
| `lead-hole/hole_twin.c`, `lead_one.cpp`, `mix_ok_twin.c` | error / refused / refused | same | same |
| `m1-item2/a, a2, a3, a4` (ghost in a statement expression) | refused `cerastes-ghost` | same | same |
| `m1-item2/n1..n8` | refused (`cerastes-ghost`, or EDG #1166 for n1, n4, n5, n6) | same | same |
| `fd/` (22 programs) | refused, except `c5.cpp` verified (its `r == 4` is the right value) | same verdicts | same verdicts |
| `kl/` (9), `z20..z24` (5) | refused | same | same |

`hole.c` at the pin is not verified: the permission error on `g` stops it.

## Type transforms (`internal/notes/m5b.md`, owed item 8)
| Form | Pin | Merge and tip |
|---|---|---|
| `__remove_pointer(int*) x = 0;` statement | refused (EDG #254, #29, #20, #65) | **verified** |
| as the first parameter | refused (EDG) | **verified** |
| as a functional cast | refused (EDG) | **verified** |
| under `sizeof` | refused (EDG) | **verified** |
| `__remove_extent(int[n++]) x = 0;` | refused (EDG) | refused `unsupported_declaration` (a variable length array) |

## `--dump_configuration` of `cerastes-fe` (pin, merge, tip; `config/*.txt`) [R]
1547 macros each. **No configuration value that shapes the front end or the IL moved.** All differences:
| Macro | Pin to merge and tip | cerastes sets it (`cmake/EdgFrontEnd.cmake`)? |
|---|---|---|
| `BUILD_IDENTIFIER` | new in the list, "not defined" (upstream's `version.h`) | no; an identity string |
| `DEMO_VERSION_ID` | gone (was "not defined") | no; upstream removed it |
| `CPPCLI_PORTABLE_ASSEMBLY_PATH` | `/work/cerastes/third_party/edg/...` to `/work/compiler/...` | no; it is the tree's path (the override), not a change |
| the header comment `version` | build date and format | - |
Merge against tip: the date line only. `ALL_TEMPLATE_INFO_IN_IL` 1 (cerastes sets it), `PARENS_IN_IL` 0 and
`CREATE_LEXICAL_TYPEREFS` 0 at all three: `cb9b7b6ac5` changes CI presets, not the defaults cerastes builds with.

## Not done yet
The `RAF_FIRST_DECLARATION` probe row (running); the verification of changed Viper with both binaries is **not needed**:
no `.vpr` differs.

## Files
`build/m5b/s1/box/lists/` (name lists and unified diffs, `probe-table.txt`), `build/m5b/s1/box/scripts/`; on the box
`~/cerastes-m5b/base/build/m5b/` (all outputs: `base-*`, `merge-*`, `tip-*`, `config/`, `logs/`).

# il-analyst-5, report 1 (M5b keep-written, half A, a1): T-V, T-I and the wrong programs at the fork's final tip 59dcfb6e98

## Outcome
**No unsound finding: no computed value holds a field.** T-I, final tip against kw-snap-4, 24,322 runs [run]: 23,946 same
IL, 366 refused by both (same exit and output in all), **10 differ, all from 0036** (`string_view::compare`, 2 -> 1). None
for the literal-operator-template mark, `pop_macro` or 0037 to 0039. `tables/ti.md`, `tables/tv3.md` ("Final tip").

## FLIPS (front end alone, pin against tip: exit status and every message, all 24,322 runs, with the driver's diagnostic options) [run]
Only two files (`msgs.tsv`, `msgs2.tsv`; examples and `invariant_shadowed_using_enum.cpp` same):
1. `tests/scalar/negative/attr_dropped_using_enum_linkage.cpp`: two new warnings `#1847-D attributes are not allowed here`,
   **L20** (`[[maybe_unused]] using enum F;`) and **L22**. The harness fails on unlisted warnings. Its errors are unchanged
   (driver: L22, L24 `unsupported_attribute`, warning #1865 at L24, pin and tip).
2. `reject_constant_dropped_bound_wrong.cpp`: `error #175-D: subscript out of range` at **L36**; the encoder never runs, so all
   six expected lines (L22, 35, 48, 60, 72, 83) go.

## Driver flips against `expect:` lines (`cerastes verify`, `silicon_timeout`; tip built with java=/bin/false) [run]
These come from the kept expressions and 0036, in the unchanged encoder (`i5/`, `i6/`):

| test (`tests/scalar/negative/`) | expected now | tip |
|---|---|---|
| `reject_constant_dropped_sizeof_wrong` | `unsupported_expression` L12 | the same **plus `unsupported_declaration` L12** (VLA) |
| `reject_constant_dropped_converted_wrong` | 15 lines | **L156 -> `case_not_in_enumeration`; L239 not reported** |
| `reject_constant_dropped_loop_wrong` | L25, 43, 60, 79, 95 | the same **plus L12** (the `#define` line) |
| `reject_mode_query_dropped_bound_wrong` | L13, L14 | **L15 only** |
| `reject_mode_query_names` | L24..49, 54, 55, 63, 69, 73 | **54, 55, 69, 73 missing; L56 new** |
| `reject_statement_expression_dropped` | L12, L19 | **L19 -> L20** |

- L239 of `converted` is still refused when it stands alone (`probe/el5.cpp`); the driver prints "computed without keeping"
  only when nothing else failed (`verify_main.cpp` about 897 [read]; `probe/el3.cpp` [run]). Same IL either way.
- The text checks of 1610/1611 also come after the encoder, which now errs first: [inferred] that this is why L13, L14, 69
  and 73 are gone.
- Same lines and categories (messages may differ): `reject_constant_dropped_{address,case,label_converted,value}_wrong`,
  `reject_constant_{array,global}_element_wrong`, `reject_mode_query_contract`,
  `reject_statement_expression_{argument_order_wrong,no_semicolon_wrong}`; the 60 files of il-analyst-4's causes B and C
  give the same diagnostics at pin and tip. Files with cause A only were not run through the driver.

## The 62 wrong programs (`tables/tw.md`, "Final tip")
All 62 refused at the tip (58 exit 2; rows 27, 29, 47, 48 exit 3). 33 rows change value by 0036 (rows 21 to 23, 26 to 34,
37, 41 to 49, 51 to 61): the front end now agrees with the compilers. Rows 21 and 22 are now refused by error 175.

## How, and limits
Binaries `il-analyst-5/s4/out/{cerastes-fe,cerastes}` (`build.sh`; build trees deleted). No prover, no Java could start at
the tip; the pin's driver with the hook starts Java and kills it, as test-mutator-A did. The message scan's first pass showed
17 false `sysroute_*` differences (my include path broke their `<../tests/...>`); re-run fixed (`msgs2.py`). For about 3
minutes I ran 16 jobs, over the 14 allowed (load about 19). Counsel calls: none. Nothing of mine is running.

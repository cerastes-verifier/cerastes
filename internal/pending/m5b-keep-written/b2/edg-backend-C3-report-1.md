# edg-backend-C3, report 1: asm3

S = build/m5b-keep-written/b2. **S/frozen/asm3** = 89aeba1843 + the four diffs over fork **9613577df0** (checkout `S/fork-161b`, headers
`S/edg-backend-C3/gen-161b`: keep both). `S/drafts/final/{macos,c7,literals,commit3}.diff` apply in this order on 89aeba1843 and equal `S/asm/src`
(clang-format clean). `c7.diff` needs the fork's `unattached_contract_attributes`, so it goes with or behind the pin; the guard `#error` for
`EDG_LATER_CONTRACTS_KEPT` is added to `S/drafts/pin/guard.cpp`, not to asm3. `S/fork-b624` and `S/fork-8e39` are removed.

## What the diffs hold beyond asm2
| Diff | New |
|---|---|
| c7 | static_assert with an unread condition: no C7 findings (they are walked last); 2039 (later contracts of routines and of redeclared typedefs); C7 (v) `T{}` |
| literals | the number rule behind macro expansion (two_readings.{h,cpp}), with the `-9223372036854775807 - 1` / `LLONG_MIN` advice; the scan's rule is gone |
| commit3 | C4 tightened (deduced return, library members, no C++ library header read); C8 (reached declarations, string literals, braced class lists); `IlEntities::using_decls` |

## For you
- **`T{}`, one step past your wording:** besides <cerastes.h>'s template parameters I also pass by template parameters **without a position** (the
  front end's built-in templates declare a `T`; without this `typedef int T; T{}` stayed refused). No program can name one.
- Record text: C8's braced lists and string `?:` arms as you confirmed; C7 (v) as ruled, (a) and (c).

## Over-refusals a user can meet (all fail closed; page text)
- A call in a bound after any C++ library header, `<stdlib.h>` and `<cstddef>` among them.
- C8: all of the program's declarations count where a `using` can bring the name in, and outside a function body.
- Later contracts: a name or type of the library (`std::size_t`), a member of a template instance, a builtin (`offsetof`) are refused there even in the
  same words.
- `T{}`: the typedef of the enumeration's own name (`typedef enum G { C } G; G{}`) and an alias of an enumeration.
- A program or `-D` macro with a number above 2^63 - 1 without `u` is refused even unused, by the older rule of record 0011 (main has it too).

## Proof on the final build
- C++ runs: all 9,580 runs of the verified and `error` tests reach Silicon (hook; on the build before the last relaxation).
- The regeneration's eight and `constant_front_end_made*`: 24 of 24 runs reach Silicon.
- `cerastes --selftest` 1,723 passed.
- B2's 49 programs and 47 audit programs: as intended. Probes: `T{}` (tbrace, the C++ library row's three), typedef redeclarations (F5's four),
  later contracts, C8 reach, numbers.
- Texts of pp_paste_*, pp_system_*, source_integer_*_in_if, own_text_header_ends_in_brace against proof/p3base: 96 runs, none differs.
- Generated comparisons: 21,000 scalar braced cases (differences only with reference parameters or a string literal); 2,300 string-literal forms.

## Not run
`run_tests.py`, the regeneration, the other refusal texts, macOS, lint, docs, `cerastes-vir-selftest`. C runs: the 1,156 files that declare a contract
(2,263 runs, none refused) ran before the `T{}` change, which is C++ only.

## Draft tests that do not match (test-mutator-E)
- `2029/.../literal_above_long_max_written_unsigned.c`: the `#define NEVER_USED ...` line is refused by the older macro rule: delete it.
- `2029/.../reject_large_decimal_literal.cpp`: its `BIG` macro pair is refused by the back end first, so the other lines are not reported: own file
  (without it exactly 8 errors, L16 to L23).
- Tests owed for what is new: B1 to B4, `T{}`, later contracts, a pasted number.

Counsel calls: none.

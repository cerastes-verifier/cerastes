# test-mutator report 1 (M4.7 s3): Part B's tests, written from the rule before its code

## Outcome
62 files in `$S/part-b-tests/` (not in `tests/`): memory 16, memory-negative 42, annotations 1, annotations-negative 3.
**No verifier run, no build, no front-end run: every outcome below is a prediction.** [R] Checks that did run:
`run_tests.py --check-headers` on a throwaway mirror of the tree (62 of 62 headers ok, twin and native-ok area rules
included; mirror removed); gcc and clang `-fsyntax-only -Wall -Wextra -Werror` pass on every file (c23, and c++20 for
dual-mode), except `typedef_function_type_other_annotations.c`, whose raw `[[cerastes::pure]]` / `predicate` they warn
on (it has no native-ok). `typedef_function_type_other_annotations.c` was skipped in the second pass.

Destinations: `memory/` -> `tests/memory/`, `memory-negative/` -> `tests/memory/negative/`, `annotations/` ->
`tests/annotations/`, `annotations-negative/` -> `tests/annotations/negative/`. Twin lines name the destinations.
**F3:** the new positive is `tests/annotations/requires_on_typedef.cpp`; Commit 4 deletes
`tests/annotations/negative/requires_on_typedef.cpp` (its expect line goes: that is F3).

Over the plan's "about 35": each extra is a rule with no other must-verify or must-fail test, mostly forced by the area
rule (every positive needs an `error` twin in every mode; a `rejected` twin does not count). If some must go, the pairs
whose rules Part A/X already hold for plain types are `static_consume(+_use)`, `global(+_needs_more)`, `values_no_null`.

## Table (file without `fnptr_ct_` / `.c`; item = briefing item; line = expected line; "sure" = from the rule and existing pins)

| File (negative) | Item | Expected | Twin of | Unsure why |
|---|---|---|---|---|
| values_requires | 1 | precondition L15 | values | sure |
| values_needs_more (only implementer is stronger) | 1 | check L23 | values | sure |
| values_no_null | 1 | null-dereference L14 | values | sure |
| permissions_missing | 1 | permission L16 | permissions | sure |
| permissions_old | 1 | postcondition L18 | permissions | sure |
| global_needs_more | 1 | postcondition L19 | global | sure |
| heap_use_after | 1 | permission L21 | heap | sure (as heap_consume_use_after) |
| impl_requires (boundary, declared-only argument site) | 2 | function-type:precondition L25 | impl | sure |
| impl_promises_less (off by one) | 2 | function-type:postcondition L21 | impl | sure |
| impl_needs_owns | 2 | function-type:permission L21 | impl | sure |
| impl_global | 2 | function-type:permission L24 | impl | sure |
| impl_keeps_block | 2 | function-type:leak L20 | heap | fairly sure |
| impl_no_block (declared-only) | 2 | function-type:permission L16 | heap | the row order at the dispatcher's return (an internal WF row stands before the token row, lower.cpp ~9610) |
| impl_two_types | 2 | function-type:postcondition L23 | impl | sure |
| impl_plain | 2 | function-type:precondition L20 | impl | sure |
| same_type_wrong | 3 | check L20 | same_type | sure |
| mixed_contract_types | 3 | rejected unsupported_expression L23, L28, L34 | same_type | tag from fn_expr (encode.cpp:26207); the record's text must name both types |
| mixed_plain | 3 | unsupported_expression L26, L31, L36, L42 | same_type | same |
| mixed_compare (?:, ==, !=) | 3 | unsupported_expression L19, L25, L30, L35 | same_type | same |
| spellings_implementers | 4 | 6 x function-type:postcondition L55, L61-L65 | spellings | `typeof` (L55): P94 (d) not reported |
| spellings_cpp_implementers (.cpp) | 4 | 5 x function-type:postcondition L60, L66-L69 | spellings_cpp | `decltype` (L60), using-declaration: P94 (d) |
| redeclared_plain | 4 | annotation_mismatch L13, L19 | spellings | line = the second declaration, as fnptr_reject_redeclared_enum |
| typedef_twice_requires | 5 | precondition L19 | typedef_twice | sure |
| typedef_mismatch | 5 | rejected attr_redeclaration_mismatch L10, L13, L16 | typedef_twice | sure ([R] `p94d/twice.c.err` shows these lines' shapes) |
| reject_declared_through | 5 | unsupported_declaration L11, L17 | typedef_twice | **tag guessed** |
| reject_marker (must_init, owning, not_invalidating) | 5 | unsupported_type L21, L26, L31 | permissions | **line guessed** (use, as the pointer-typedef pins; could be the typedef) |
| reject_higher_order | 5 | unsupported_type L17, L22 | values | **line guessed** (use vs typedef) |
| reject_instance | 5 | unsupported_annotation L19 | permissions | tag as pred_reject_instance_bodiless; a second report at the use is possible |
| reject_string | 5 | unsupported_annotation L9 | permissions | **tag and line guessed** |
| reject_seq_shape | 5 | unsupported_annotation L11 | values | **tag and line guessed** (could be `sequence`) |
| reject_partnerless (0052 2a) | B2 | unsupported_annotation L11, L15 | heap | line of each `ensures`; second form's tag |
| reject_compare (0037 item 12) | B2 | unsupported_expression L9 | framed | fairly sure |
| untied (0054 item 2) | B2 | permission L11 | tied | line = the ensures clause |
| illframed | 7 | permission L10, L13 | framed | **unsure**: whether the dispatcher itself reports a second (internal, so exit 3) error on an ill-framed contract, or the calls add rows |
| static_handed_stale | 6 | check L25 | static_handed | fairly sure |
| static_compare_handed | 6 | check L18 | static_compare | fairly sure |
| static_not_handed_stale | 6 | check L18 | static_not_handed | sure |
| static_reject_owning (A) | 6 | unsupported_declaration L21 | static_not_handed | sure |
| static_reject_hidden (B) | 6 | unsupported_declaration L15 | static_not_handed | sure |
| static_reject_nested (C) | 6 | unsupported_declaration L26 | static_not_handed | sure |
| static_exported | 6 | check L17 | static_internal | sure |
| static_consume_use | 6 | permission L20 | static_consume | sure |
| annotations: requires_on_typedef_call.cpp | 8 | precondition L12 | requires_on_typedef | sure |
| requires_on_typedef_positions.cpp | 5 | frontend-error wrong_entity_for_attribute L12, L16, L21, L30, L35, L37 | requires_on_typedef | fork tests GH-typedef-fn-err cases 1, 6, 5, 7, 9, 14 [R]; recovery across six in one file not checked |
| typedef_function_type_other_annotations.c (decreases, pure, predicate) | 5 | wrong_entity_for_attribute L8, L10, L12 | requires_on_typedef | fairly sure |

## Positives (all `verified`)
| File | Item | Holds | Unsure why |
|---|---|---|---|
| values | 1 | value clauses, named result, a loop whose bound needs the type's `ensures` | - |
| permissions | 1 | owns + cerastes_old, reads + result | - |
| global | 1 | a file-scope variable in the contract | - |
| heap | 1 | fresh block handed over (two `ensures`: block, then `*r == 0`), a consuming type. **Deviation:** `cerastes_owns_block(r)`, not the briefing's `(*r)` | whether the block atom frames `*r` in the second clause of a bodiless contract |
| impl | 2 | defined and declared-only implementers, two types + plain, conversion at a declared-only function's argument | - |
| same_type | 3 | `typedef K U;` same type; `=`, `==`, `!=`, `?:` | - |
| spellings, spellings_cpp | 4 | T *p, T p, U *p, PT p, const PT p, typeof; namespace, using-declaration, namespace alias, extern "C", decltype | typeof / decltype until P94 (d) |
| typedef_twice | 5 | same list twice (other names) | - |
| framed | 7 | reads(*p) before `*p` | - |
| tied | B2 | `*pp == old(*pp)` on a borrowed block through a load | - |
| static_handed, static_compare, static_not_handed, static_internal, static_consume | 6 | handed-out result written and read; a local nobody hands out is not the result; (A)-(C) shapes not handed out; internal owner; lent amount beside a consuming type | static_not_handed: three `static` locals and three types with owned outputs in one file, **may be slow** (split by function if it is) |
| annotations/requires_on_typedef.cpp | 8 | F3 flipped, with implementer and caller | - |

## Not written (and why)
1. Two typedefs of one name merged by using-declaration / using-directives (record item 12): the reader's outcome is
   P94 (d)'s, not reported when I wrote (`p94d/merge.cpp` holds the shapes). **One pin is owed** once it is known; if the
   reader can silently take one contract, that is a wrong-verification path.
2. `auto` deduced spellings (`auto q = p;`): same dependency.
3. A typedef without a prototype (B4): only reachable in C17; the harness runs `.c` as c23.
4. A converted function with `cerastes_string` to a contract type: the plain pin fnptr_reject_designator_string.c holds
   the path. 5. B3 at `return`: Part R. 6. `noexcept`/attributed typedefs: Part A's allow-list.

## For the orchestrator
- B2 has pins here that the briefing's list did not name (partnerless, compare, untied/tied). They are the ones that
  catch a reader that takes K under the rules of a function **with** a body, which would make `fnptr_ext_<k>`'s trusted
  `ensures` unchecked in the unsound direction. Keep them.
- The guessed tags/lines above should be settled by edg-backend against the built reader **before** an expect line is
  changed to match output: each change is a re-expectation with a reason.

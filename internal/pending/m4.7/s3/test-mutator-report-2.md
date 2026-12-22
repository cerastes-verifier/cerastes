# test-mutator report 2 (M4.7 s3): the five additions

## Outcome
All five are done, outside the tree, with no verifier run. `part-b-tests/` now holds **73 files**: report 1's 62 (all
kept), 9 new tests and 2 doc examples. [R] `run_tests.py --check-headers` on a throwaway mirror (tests, the two doc
examples, and the existing positive the auto pin twins): 75 of 75 headers ok. gcc and clang `-fsyntax-only -Wall
-Wextra -Werror` pass (c23, and c++20 where dual or .cpp) on everything but
`typedef_function_type_other_annotations.c` (raw attributes, as before). Every outcome below is a prediction.

## New and changed files (`fnptr_ct_` and the directory's path left out where obvious)

| File | Add. | Expected | Twin of | Unsure why |
|---|---|---|---|---|
| memory-negative/reject_merged_names.cpp | 1 | rejected unsupported_declaration L17, L33, L54, L65, L75 (two using-declarations; two using-directives; plain then using-declaration; alias nothing merges; block scope) | names | **tag**; line = the second typedef or alias in source order; five pairs under five names in one file, so one report per pair |
| memory/names.cpp | 1 | verified: `int(int)` and `long(long)` of one name; one typedef through a using-declaration and a using-directive | - | `using namespace` into a namespace named by a qualified name |
| memory-negative/names_wrong.cpp | 1 | check L23 | names | sure |
| memory/block_typedef.c (c-only) | 1 | verified | - | the block-scope typedef cannot carry a contract itself (front end), so it is `typedef second_pick_fn pick_fn;`: the inner name's contract is the other type's |
| memory-negative/block_typedef_outer.c | 1 | check L26 | block_typedef | sure |
| memory-negative/reject_declared_through.c (rewritten) | 2 | unsupported_declaration L16 (only declared, called), L20 (beside its prototype with a contract), L22 (before a definition), L32 (after one), L34 (through `typedef T U;`) | typedef_twice | **tag**; a `call_without_contract` beside L16's report is possible; L20 has the prototype first ([R] `p94d/six/own_then_T.c` shape; the other order not pinned) |
| memory-negative/reject_declared_main.c | 2 | unsupported_declaration L10 | static_internal | tag |
| memory/spellings.c, memory-negative/spellings_implementers.c (changed) | 3 | `__typeof__(limit_fn) *` added; the twin now has 7 rows: L58, L69-L74 | spellings | - |
| memory/spellings_c.c (c-only) | 3 | verified: `auto`, `typeof(p)`, `typeof(T) *` as parameter and local | - | C `auto` reads `declared_type`: what that is for a C `auto` was only seen refused today |
| memory-negative/spellings_c_implementers.c | 3 | 4 x function-type:postcondition L24, L31, L43, L49 | spellings_c | same |
| memory-negative/fnptr_reject_auto_cpp.cpp (**no pin in tests/ held it**, [R] `grep -w auto tests/memory/*/fnptr_*`) | 3 | unsupported_type L12 (plain), L18 (contract type) | tests/memory/fnptr_local_reassign.c | tag from fn_type_of's default; **the contract row flips if the reader takes `type` for a C++ auto** (edg-backend's open question); the plain row holds today, so it can land before Part B |
| doc/annotations/function_type.c | 4 | verified (tags `type`, `call`, `convert`) | - | - |
| doc/annotations/function_type_error.c | 4 | error function-type:precondition L20 (tag `source`) | - | sure |

`decltype` is in `spellings_cpp` (report 1). Its `typeof`/`decltype`/using-declaration "unsure" notes are settled by
P94 (d): every single-declaration spelling reaches the list. Report 1's one owed pin (the lookup merge) is addition 1.

## The doc examples
The story: `typedef bool keep_if(int x)` with `requires(x >= 0)` and `ensures(r, !r || x > 0)`; `share` divides 100 by
the first kept index, so the division is safe only by the type's `ensures`; `is_lucky` satisfies the type; `main` passes
it. In the error example `is_small` requires `x > 0` and `main` calls `keep(0)` through it, so the page shows what the
refusal prevents. Predicted output (for the page's `(output)`, to be taken from a real run):
``function_type_error.c:20: error: function-type: `is_small` does not satisfy `keep_if`: [precondition] the precondition of `is_small` may not hold`` plus its note.

## On your page draft (`drafts/annotations-function-types.adoc`)
1. "it may use `cerastes_owns`, `cerastes_reads`, `cerastes_old_value` and the result's name": I think `cerastes_old` is
   meant; `cerastes_old_value` is for a getter's application, which needs a predicate, and the type takes none. [I]
2. The last rule says "in two namespaces". Record item 12 refuses the pair wherever the two stand, a block-scope
   typedef and an alias-declaration included. [R]
3. The draft's include is `example$annotations/...`; the examples' two files are in `doc/annotations/` here.

## Addition 5
Skipped, as said.

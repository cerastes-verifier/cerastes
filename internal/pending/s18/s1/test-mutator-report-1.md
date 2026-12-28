# test-mutator report 1 (S18 session 1, briefing 1, with the forms added in flight), 2026-12-27

## Outcome
- [R] Drafts written: 50 rejected tests, 1 `error` twin, 17 `verified` positives, 66 helper headers, under
  `test-mutator/drafts/tests/annotations/` (paths as in `tests/`). Nothing in `$W/tests/`. Generator: `test-mutator/gen.py`
  (edit it, not the drafts).
- [R] On the base binary (`d4eb58ca9f`, a copy in `test-mutator/bin/`) every rejected draft `a` verifies, every `b`
  verifies, every positive verifies (`test-mutator/out/{final,round5,round7}/`). The `error` twin gives `check` at L32
  in both modes, as expected. So each rejected draft flips from `verified` to `rejected` with H1.
- [R] Question 1730 drafts (`drafts/tests/memory/`): both give today's outcome on the base (positive `verified`, twin
  `precondition` at L22); line numbers unchanged.
- [R] Header grammar, native-ok policy, twin naming and orphan headers: 0 problems by my script
  `test-mutator/headers_check.py`, which calls `run_tests.py`'s functions. The 17 positives compile under
  gcc and clang with `-Wall -Wextra -Werror` (`test-mutator/native.sh`).
- Not run: the drafts through `run_tests.py` (they are not in `tests/`); any linked a+b program; `run_contracts.py`.
- Counsel calls: none.

## To copy into tests/
- `drafts/tests/annotations/{*.c,*.cpp,negative/,headers/}`, all of it.
- `drafts/tests/memory/contract_incomplete_in_header.c`, `negative/contract_incomplete_in_header_requires.c`,
  `headers/incomplete_widget_private.h` (with Commit 2; the diff is lines 9 to 11 of each).
  NOT `headers/incomplete_widget_contract.h` (an unchanged copy) and NOT
  `negative/contract_incomplete_in_header_defined_here.c` before Commit 2.

## Needs a decision or a check on the first build
1. **Reports at one line.** [R] `judge_header_ends` in the tree being written reports with several texts at one include
   line (N3, a macro call crossing the end, a `#` inside a line). My drafts expect ONE error per line. Where
   `macro_over_end`, `macro_over_two_headers` or `invocation_around_include` print two at a line, either the code keeps
   one per line or the expects gain a line (question 160). Recommended: one report per include line.
2. **Second report at the include line.** [R] By item 26's text, and by the in-progress `two_readings.cpp` (brackets are
   counted over the primary file's tokens too), a wrapped or data include is refused twice: at the live text and at the
   include. Expected so in `x_macro`, `data_include`, `include_in_{namespace,extern_c,function}`. [I] If only one is
   wanted, say which.
3. **Self include with no user header.** Item 25 lists "an include of itself", but "Terms" says a run that opens no user
   header is not touched. [R] The headerless form verifies on the base
   (`pairs/probes/probe_self_no_user_header.c`). My `self_include.c` includes a user header too, so it does not depend on
   the answer. It is not a hole as far as I can tell [I]. Recommended: say in the record which it is.
4. **Line of `defined_here`** (Commit 2): item 27 puts the report at the definition in the primary file, so the draft
   expects L7 (`struct widget {`). [I] Check it on the first build with H2.

## Forms that are refused already, so no test (the base's own report)
| form | base's refusal [R] |
|---|---|
| overload that the contract's call selects (`pure` in the .c file) | item 8: "`pick`, a specification function that each file ... defines for itself" |
| enumerator; internal-linkage `constexpr` | item 8: "`N`, a constant that each file ... declares for itself" |
| `#line` | `line_directive_in_verify` |
| `#pragma pack(1)` | `unsupported_declaration` (packing) |
| another pragma (`STDC FP_CONTRACT`) | `unsupported_pragma` (only `once`, `push_macro`, `pop_macro`, `GCC diagnostic` pass) |
| contract on a block-scope declaration | EDG `attribute ... does not apply here` / "can name the result only after ..." |
| `__has_warning(`, `__has_cpp_attribute(` over an include (form 20) | `config_macro_read` at the operator |
| type alias over a class (static member; nested type) | `unsupported_declaration` (M7); the test uses a namespace enum |
The function-body form is kept with a header that holds only a `#define` (a contract there is refused already).
Not tried: `#include_next` of a system header, `#embed`, `#import`, `__BASE_FILE__`/`__INCLUDE_LEVEL__` through `-D`.

## Facts found on the way
- [R] `macro_over_end.c` compiles with clang but not gcc; `macro_over_two_headers.c` and `invocation_around_include.c`
  compile with neither. These are wrong verifications of cerastes's front end only. The raw `[[cerastes::ensures`
  variant (`header_ends_inside.c`) compiles with all of them.
- [R] `#include_next` in the primary file warns `include_next_in_primary_source_file`; the test lists the warning.
- [R] `include_in_extern_c`, `include_in_function`, `x_macro`, `data_include`, `self_include`, `base_file`,
  `include_level_in_define`, `system_parameter_name`, `name_in_skipped_group` are refusals of the rule with no pair of
  two answers (not holes, or none written). `include_in_extern_c`'s `b` gives the same answer.

## Commit 2 (H2) list, to write in briefing 2 or later
- The cold reads' forms of the plan §3 "Commit 2" (owns_block, range atom, predicate, `owning` with and without a count
  on a parameter and a result, the `owning` member, `extern int table[];`).
- The old form of 1730: `drafts/tests/memory/negative/contract_incomplete_in_header_defined_here.c` ([R] `verified` on
  the base; the orchestrator's linked pair is in `orch/p1730/`).
- `cerastes_live` over an opaque structure the .c file defines.
- A header's predicate that owns a structure the .c file defines, in C, in a form the base accepts (a nested predicate).
- Must-verify: §3's list.

## Table: form, base on `a`, base on `b`, expected lines
Drafts are `drafts/tests/annotations/negative/own_text_<form>`; `b` is `pairs/negative/own_text_<form>`. C = c23.
`b` "none": the form has no pair.

| form | `a` on base | `b` on base | expect |
|---|---|---|---|
| `define_contract.c` | verified (C+C++) | verified (C+C++) | L5 |
| `define_enumerator.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_bound.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_in_if.c` | verified (C+C++) | verified (C+C++) | L5 |
| `define_in_ifdef.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_in_defined_macro.c` | verified (C+C++) | verified (C+C++) | L5 |
| `define_pasted.c` | verified (C+C++) | verified (C+C++) | L5 |
| `define_pasted_enumerator.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_erasing.c` | verified (C+C++) | verified (C+C++) | L5 |
| `define_function_like.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_quiet.c` | verified (C+C++) | verified (C+C++) | L4 |
| `define_guard.c` | verified (C+C++) | verified (C+C++) | L5 |
| `undef_hides_enumerator.c` | verified (C+C++) | verified (C+C++) | L5 |
| `push_macro.c` | verified (C+C++) | verified (C+C++) | L5 |
| `pop_macro.c` | verified (C+C++) | verified (C+C++) | L5 |
| `typedef.c` | verified (C+C++) | verified (C+C++) | L4 |
| `struct.c` | verified (C+C++) | verified (C+C++) | L4 |
| `inline_constexpr.cpp` | verified (C++) | verified (C++) | L4 |
| `using_directive.cpp` | verified (C++) | verified (C++) | L6 |
| `using_declaration.cpp` | verified (C++) | verified (C++) | L5 |
| `namespace_alias.cpp` | verified (C++) | verified (C++) | L5 |
| `type_alias_qualifier.cpp` | verified (C++) | verified (C++) | L5 |
| `inline_namespace.cpp` | verified (C++) | verified (C++) | L4 |
| `include_in_namespace.cpp` | verified (C++) | verified (C++) | L7,L8 |
| `include_in_extern_c.cpp` | verified (C++) | verified (C++) | L7,L8 |
| `include_in_function.cpp` | verified (C++) | none | L5,L7 |
| `between_includes.c` | verified (C+C++) | verified (C+C++) | L6 |
| `x_macro.c` | verified (C+C++) | none | L7,L8,L9 |
| `data_include.c` | verified (C+C++) | none | L6,L7 |
| `gnu_source.c` | verified (C) | verified (C) | L6 |
| `command_line_defined.c` | verified (C+C++) | verified (C+C++) | L5 |
| `header_ends_inside.c` | verified (C+C++) | verified (C+C++) | L4 |
| `header_ends_inside_skipped.c` | verified (C+C++) | verified (C+C++) | L4 |
| `header_ends_inside_initializer.c` | verified (C) | verified (C) | L5 |
| `self.c` | verified (C+C++) | verified (C+C++) | L4 |
| `macro_over_end.c` | verified (C+C++) | verified (C+C++) | L4 |
| `macro_over_two_headers.c` | verified (C+C++) | verified (C+C++) | L5,L6 |
| `header_ends_without_semicolon.c` | verified (C+C++) | verified (C+C++) | L4 |
| `invocation_around_include.c` | verified (C+C++) | verified (C+C++) | L7 |
| `self_include.c` | verified (C+C++) | none | L8 |
| `include_level.c` | verified (C+C++) | verified (C+C++) | L4 |
| `include_level_in_define.c` | verified (C+C++) | none | L4 |
| `base_file.c` | verified (C+C++) | none | L4 |
| `system_parameter_name.c` | verified (C) | none | L7 |
| `header_ends_in_brace.c` | verified (C) | verified (C) | L5 |
| `header_ends_in_digraph.c` | verified (C+C++) | verified (C+C++) | L5 |
| `include_next.c` | verified (C+C++) | verified (C+C++) | L7,L8 |
| `digraph_include.c` | verified (C+C++) | verified (C+C++) | L5 |
| `computed_include.c` | verified (C+C++) | verified (C+C++) | L4 |
| `name_in_skipped_group.c` | verified (C+C++) | none | L4 |

## Positives (all `verified` on the base, `native-ok`), with the test whose `twin:` names each
- `own_text_alias_across_headers.c` <- `own_text_define_in_defined_macro.c`: a contract macro's alias defined in one header and used in another
- `own_text_alias_in_c_file.c` <- `own_text_invocation_around_include.c`: a header's alias of a contract macro, used in this file below the includes
- `own_text_conditional_include.c` <- `own_text_define_in_if.c`: a conditional with an `#error` under it, and the include under a conditional
- `own_text_config_wrapper.c` <- `own_text_define_erasing.c`: a header that holds the configuration macro and then includes the configurable header
- `own_text_define_below.c` <- `own_text_define_pasted.c`: a `#define` below the includes while a header's prototype names a parameter `N`
- `own_text_extern_c_header.c` <- `own_text_include_in_extern_c.cpp`: a header whose text stands in `extern "C" {` under `#ifdef __cplusplus`, and `[[` follows it
- `own_text_feature_header.c` <- `own_text_gnu_source.c`: a feature-test macro in a header that the file includes first: the way out of a macro above a user header
- `own_text_gnu_source_no_user_header.c` <- `own_text_define_guard.c`: a feature-test macro in a file that includes no user header: unchanged
- `own_text_includes_first.c` <- `own_text_includes_first_wrong.c`: includes first, then anything: a typedef, a macro, a structure, functions
- `own_text_last_header_body.c` <- `own_text_include_next.c`: the last header ends in a function body, and `[[` follows it
- `own_text_last_header_defines.c` <- `own_text_data_include.c`: the last header holds only `#define`s
- `own_text_system_above.c` <- `own_text_between_includes.c`: system headers included above the user header
- `own_text_system_name_below.c` <- `own_text_system_parameter_name.c`: a `#define` of a name that a system header holds, written below the includes: the way out
- `own_text_unused_define.c` <- `own_text_define_contract.c`: a `#define` above the include that no file of the run names or expands
- `own_text_x_macro_in_header.c` <- `own_text_x_macro.c`: an X-macro list that a header configures and includes itself: the way out of 1717
- `own_text_last_header_namespace.cpp` <- `own_text_digraph_include.c`: the last header ends in the `}` of a namespace, and `[[` follows it
- `own_text_using_below.cpp` <- `own_text_using_directive.cpp`: `using namespace std;` below the includes

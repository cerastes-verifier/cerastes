# Tests and goldens that depend on the C++ library

I only read files; nothing was built or run. Statements about libstdc++ come from its headers in `/usr/include/c++/15` and `/usr/include/c++/16`.

- **Tree:** paths are relative to LIVE (`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b`), read while its session was at work. **[L]** marks a file that exists only in LIVE. LIVE adds tests and changes no existing one.
- **Roots:** `run_tests.py` collects `tests/` and `doc/modules/ROOT/examples/`. `tests/differential/verifast` is skipped and is left out of every count.
- **Slip:** one of my shell calls contained `cd /dev/null`. It failed and changed nothing.

## 6. Totals

| | LIVE | BASE |
|---|---|---|
| `.cpp` tests | 1451 | 1358 |
| `.c` tests | 11727 (11107 also run as c++20) | 11712 |
| Tests that include a C++ library header, all `.cpp` | 121 | 82 |
| of these, with a class or function header | 108 | 71 |
| Goldens in all | 136 | not counted |
| Goldens that name libc++ | 10 | same 10 |

- The 121 files have 260 expect lines: 152 rejected, 29 error, 28 verified, 28 native-ok, 10 frontend-warning, 10 golden, 3 frontend-ok.
- **No `expect:` line quotes library text** (`std::__1`, `_LIBCPP`), and none points into a library header. Every position in another file is in `tests/**/headers`, `tests/vlibc/negative/user_tree` or `third_party/vlibc`.
- The dependence is in the program text instead. 18 expect lines in 13 files rest on libc++ by name or by design (section 3).

### A larger group outside your header definition
In c++20 mode the `.h` headers also go through the C++ library.
- libc++ 21 wraps `stddef.h`, `stdlib.h`, `string.h`, `stdio.h`, `stdbool.h`, `float.h`, `math.h` and others. libstdc++ wraps only `stdlib.h`, `math.h`, `complex.h`, `fenv.h`, `stdatomic.h`, `stdbit.h`, `stdckdint.h` and `tgmath.h`.
- **7589 tests** include a wrapped `.h` in C++ mode: memory 6523, annotations 512, doc examples 252, vlibc 129, scalar 116, long 42, run_contracts 15.
- **3828** of them read `<stdlib.h>` or `<vlibc/stdlib.h>`: memory 3531, doc examples 178, vlibc 39, scalar 31, long 20, annotations 18, run_contracts 11.
- libstdc++'s `stdlib.h` (line 36 on) includes `<cstdlib>` and declares `using std::malloc;`, `using std::exit;` and so on. libc++'s does not.

### `<cstdlib>` and the vlibc shim
- The driver puts the shim directory first (`src/driver/verify_main.cpp:564`).
- libc++'s `<cstdlib>` says `#include <stdlib.h>` (line 90), which finds the shim.
- libstdc++'s `<cstdlib>` says `#include_next <stdlib.h>` (line 83, in 15 and 16), which searches after its own directory. By the text, it does not reach the shim.
- `<cstring>` says plain `#include <string.h>` in both libraries.

## 1. Tests that include a C++ library header

**By area:** scalar 55, vlibc 29, annotations 13, il 10, memory 8, edg-smoke 3, long 2, doc 1. No test header under `tests/**/headers/` includes a C++ library header, so there are no indirect cases.

**By header (files):**
- cstring 25 (vlibc 23, long 2); cstddef 25 (vlibc 12, scalar 6, memory 4, annotations 3)
- string_view 21 (scalar 19, edg-smoke 2); type_traits 19 (scalar 17, memory 2)
- concepts 13 (il 10, scalar 3); numeric 12 (scalar 10, edg-smoke 2)
- cstdlib 11 (vlibc 4, scalar 3, annotations 2, edg-smoke 2)
- array 7, algorithm 7, utility 6, string 5, cstdio 5, vector 4, cstdint 4, climits 4, tuple 3, new 3
- 2 each: cassert, limits, condition_variable
- 1 each: exception, ctime, coroutine, cctype
- 2 each, only in the two `libcxx_headers` tests: chrono, filesystem, format, fstream, functional, iostream, map, memory, mutex, optional, random, ranges, regex, set, span, sstream, thread, unordered_map, variant

### 1a. Typedef or macro headers only (13 files)
- `<cstddef>`:
  - tests/annotations/requires_on_typedef.cpp, tests/annotations/negative/requires_on_typedef_call.cpp
  - tests/annotations/negative/config_read_cpp_libcpp_version.cpp (still libc++-specific, section 3)
  - tests/memory/fnptr_ct_names.cpp, tests/memory/fnptr_ct_spellings_cpp.cpp
  - tests/memory/negative/fnptr_ct_names_wrong.cpp, tests/memory/negative/fnptr_ct_spellings_cpp_implementers.cpp
  - tests/scalar/static_assert_sizeof_size_t.cpp, tests/scalar/negative/static_assert_near_sizeof_size_t.cpp
- `<cassert>`: tests/scalar/assert_cassert.cpp, tests/scalar/negative/assert_cassert_fails.cpp
- `<climits>`, `<cstddef>`, `<cstdint>`: tests/scalar/constant_written_literals.cpp [L], tests/scalar/negative/constant_written_literals_wrong.cpp [L]

### 1b. Class or function headers (108 files)
Abbreviations:
- V = `verified`; N = `native-ok`
- UE, UT, UD = `rejected cerastes-unsupported_expression`, `_type`, `_declaration`
- CMR = `rejected cerastes-config_macro_read`; PMS = `rejected cerastes-program_macro_in_system_file`; PSC = `rejected cerastes-preprocessor_state_change`; ARL = `rejected cerastes-annotation_reserved_library`
- ICE = `frontend-warning is_constant_evaluated_in_constant_expression`

**doc, edg-smoke**
- doc/modules/ROOT/examples/installation/hello.cpp | cstdio | frontend-ok
- tests/edg-smoke/hello.cpp | cstdio | frontend-ok
- tests/edg-smoke/libcxx_headers.cpp | 29 headers | frontend-ok
- tests/edg-smoke/libcxx_headers_cerastes_fe.cpp | the same 29 | frontend-warning attribute_namespace_unrecognized @ L57

**tests/annotations/**
- macro_channel_feature_libcxx.cpp | array | V ; N
- macro_channel_libcxx_nested_ok.cpp | vector | V ; N (platform: linux)
- negative/config_read_cpp_isascii.cpp | cctype | CMR @ L13 (linux)
- negative/config_read_cpp_libcpp_clang_ver.cpp | cstdlib | CMR @ L8 (linux)
- negative/macro_channel_feature_libcxx_wrong.cpp | array | error postcondition @ L14
- negative/macro_channel_libcxx_code.cpp | new | PMS @ L7 (linux)
- negative/macro_channel_libcxx_nested.cpp | vector | PMS @ L9 (linux)
- negative/macro_channel_stdio_body_cxx.cpp | cstdio | PMS @ L7 (linux)
- negative/pp_lone_quote_relex.cpp | utility | PSC @ L10, L18, L22
- negative/pp_system_macro_libcxx.cpp | cstdlib | PSC @ L12

**tests/il/** (all `<concepts>`, all `golden`)
- contrast/not_integral.cpp
- g1/check1_inc.cpp, g1/check2_uninstantiated.cpp, g1/check3_instances.cpp, g1/check4_constraints.cpp
- inventory/ops.cpp
- verifast-plain/integral.cpp, integral_fallback.cpp, integral_per_instantiation.cpp, integral_wrong_spec.cpp

**tests/long/vlibc/**
- string_cxx_strcmp.cpp | cstring | V ; N
- negative/string_cxx_strcmp_wrong.cpp | cstring | error postcondition @ L16

**tests/memory/**
- lit_has_include_system.cpp | string | V ; N
- negative/lit_has_include_system_wrong.cpp | string | error postcondition @ L12
- negative/static_local_ext_unread_pure_system_member_function.cpp | type_traits | UE @ L21
- negative/static_local_ext_unread_pure_system_member_global.cpp | type_traits | UE @ L16

**tests/scalar/**
- constant_front_end_made.cpp [L] | climits,cstddef,cstdint,cstdio | V ; N
- constant_written_library_header.cpp [L] | condition_variable | V ; N
- constant_written_through_macros.cpp [L] | ctime | V ; N
- mode_query_system_headers.cpp [L] | algorithm,numeric,string_view | V ; N
- noreturn_std_exit.cpp | cstdlib | V ; N
- static_assert_skipped.cpp | concepts,limits,type_traits | V ; N
- static_assert_skipped_gap.cpp | type_traits | V ; N
- type_trait_remove_pointer.cpp [L] | type_traits | V ; N

**tests/scalar/negative/**
- constant_front_end_made_wrong.cpp [L] | climits,cstddef,cstdint,cstdio | error check @ L41
- constant_written_library_header_wrong.cpp [L] | condition_variable | error postcondition @ L11
- mode_query_system_headers_wrong.cpp [L] | algorithm,numeric,string_view | error postcondition @ L13
- noreturn_std_exit_post.cpp | cstdlib | error postcondition @ L18
- reject_array_bound_alias_wrong.cpp [L] | numeric,type_traits | UE @ L14 ; ICE @ L14
- reject_array_bound_assignment_wrong.cpp [L] | numeric,type_traits | UE @ L14 ; ICE @ L14
- reject_array_bound_cast_typeof_wrong.cpp [L] | numeric,type_traits,utility | UE @ L14 ; ICE @ L14
- reject_array_bound_constant_p_wrong.cpp [L] | numeric,type_traits,utility | UE @ L13
- reject_array_bound_kinds.cpp [L] | numeric | UE @ L12, L18, L25, L32, L39, L46, L53
- reject_array_bound_library_past_the_limit_wrong.cpp [L] | numeric,string_view,type_traits | UE @ L15 ; ICE @ L15
- reject_array_bound_places.cpp [L] | numeric | UE @ L11, L12, L16, L23, L31
- reject_concept_id_library.cpp [L] | concepts | UE @ L10
- reject_constant_array_element_wrong.cpp [L] | string_view | UE @ L23, L35, L47, L59, L71
- reject_constant_dropped_address_wrong.cpp [L] | string_view | UE @ L21, L31, L41, L52
- reject_constant_dropped_bound_wrong.cpp [L] | string_view | UE @ L22, L35, L48, L60, L72, L83
- reject_constant_dropped_case_wrong.cpp [L] | string_view | UE @ L22, L39, L56, L74
- reject_constant_dropped_converted_wrong.cpp [L] | string_view | UE @ L36, L51, L66, L81, L96, L111, L126, L141, L156, L171, L186, L201, L216, L231, L239
- reject_constant_dropped_label_converted_wrong.cpp [L] | string_view | UE @ L21, L36, L51, L66
- reject_constant_dropped_loop_wrong.cpp [L] | string_view | UE @ L25, L43, L60, L79, L95
- reject_constant_dropped_sizeof_wrong.cpp [L] | string_view,algorithm | UE @ L12
- reject_constant_dropped_value_wrong.cpp [L] | string_view | UE @ L31, L43, L55, L67, L79, L94, L117, L129, L141, L154, L168, L181, L195, L210, L222
- reject_constant_global_element_wrong.cpp [L] | string_view | UE @ L18, L30, L42, L54
- reject_coroutine.cpp | coroutine | UD @ L11, L12, L21
- reject_declared_type_conditional.cpp | type_traits | UT @ L10
- reject_lambda_declarations.cpp [L] | type_traits | UE @ L15 to L23 (nine lines) ; UD @ L24
- reject_lambda_folded_bound_wrong.cpp [L] | type_traits | UE @ L15
- reject_lambda_unevaluated.cpp [L] | type_traits | UE @ L12, L17, L23, L28, L33, L38
- reject_library_class_sizeof_wrong.cpp [L] | string | UE @ L15, L24, L34
- reject_mode_query_contract.cpp [L] | string_view | UE @ L11
- reject_mode_query_dropped_bound_wrong.cpp [L] | string_view | UE @ L13, L14 ; frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L14
- reject_mode_query_names.cpp [L] | string_view,type_traits | UE @ L24, L29, L34, L39, L44, L49, L54, L55, L63, L69, L73 ; ICE @ L24, L29 ; frontend-warning if_consteval_nonstandard @ L55 ; frontend-warning if_consteval_in_nonconstexpr_function @ L55
- reject_noreturn_main.cpp | cstdlib | UD @ L8
- reject_sizeof_std_array.cpp | array | UT @ L9
- reject_skipped_integral_constant.cpp | type_traits | UT @ L7
- reject_skipped_is_same_array.cpp | type_traits | UT @ L7
- reject_statement_expression_argument_order_wrong.cpp [L] | string_view,algorithm,numeric,utility,tuple | UE @ L14
- reject_statement_expression_dropped.cpp [L] | string_view | UE @ L12, L19
- reject_statement_expression_no_semicolon_wrong.cpp [L] | string_view,algorithm | UE @ L13, L21
- reject_terminate.cpp | exception | rejected cerastes-call_without_contract @ L12
- static_assert_skipped_neighbor.cpp | concepts,limits,type_traits | error overflow @ L10
- type_trait_remove_pointer_wrong.cpp [L] | type_traits | error postcondition @ L13

**tests/vlibc/**
- array_shim.cpp | array | V ; N
- cstdlib_std_exit.cpp | cstdlib | V ; N
- malloc_cstdlib.cpp | cstdlib | V ; N
- V ; N each: string_cxx_{memcmp,memcpy,memset,strcpy,strlen}.cpp | cstring, and string_cxx_{overload_after_include,result_static_cast}.cpp | cstring,cstddef

**tests/vlibc/negative/**
- array_shim_post.cpp | array | error postcondition @ L12
- cstdlib_std_exit_post.cpp | cstdlib | error postcondition @ L17
- malloc_cstdlib_double_free.cpp | cstdlib | error invalid-free @ L16
- string_cxx_memcmp_wrong.cpp | cstring | error check @ L16
- string_cxx_memcpy_wrong.cpp | cstring | error check @ L16
- string_cxx_memset_wrong.cpp | cstring | error check @ L15
- string_cxx_overload_after_include_wrong.cpp | cstring,cstddef | error postcondition @ L15
- string_cxx_reject_overload_helper_ref.cpp | cstddef,cstring | ARL @ third_party/vlibc/include/vlibc/string.h:L69
- string_cxx_reject_overload_reads_range.cpp | cstddef,cstring | ARL @ (same header):L44
- string_cxx_reject_overload_strlen.cpp | cstddef,cstring | ARL @ (same header):L66, L72, L95
- string_cxx_reject_user_restrict.cpp | cstring,cstddef | UT @ L9
- string_cxx_reject_user_restrict_definition.cpp | cstring,cstddef | UT @ L9
- string_cxx_result_static_cast_wrong.cpp | cstring,cstddef | error postcondition @ L14
- string_cxx_strcpy_wrong.cpp | cstring | error postcondition @ L17
- string_cxx_strlen_wrong.cpp | cstring | error postcondition @ L15
- string_reject_reserved_definition_cxx.cpp | cstring | ARL @ L9
- string_reject_result_{bool,reinterpret,static_int}.cpp | cstring,cstddef | rejected cerastes-byte_range @ L12 (each)

## 2. Goldens

Goldens are `<test>.golden` or `<test>.<mode>.golden` beside the test. Ten name libc++, always as `std::__1::` in a concept's qualified name: 45 lines, 46 occurrences. None holds `_LIBCPP`, `c++/v1`, `/usr/` or another libc++-internal name.

| Golden | Lines with `std::__1` |
|---|---|
| tests/il/contrast/not_integral.cpp.golden | 4, 18, 27, 28 |
| tests/il/g1/check1_inc.cpp.golden | 4, 14, 24, 33, 42, 52 |
| tests/il/g1/check2_uninstantiated.cpp.golden | 4, 24 |
| tests/il/g1/check3_instances.cpp.golden | 4, 29 |
| tests/il/g1/check4_constraints.cpp.golden | 4, 12, 20, 27, 28, 37 |
| tests/il/inventory/ops.cpp.golden | 5, 22, 35 |
| tests/il/verifast-plain/integral.cpp.golden | 4, 22, 32, 47, 61, 62, 71, 81, 92, 101 |
| tests/il/verifast-plain/integral_fallback.cpp.golden | 4, 18 |
| tests/il/verifast-plain/integral_per_instantiation.cpp.golden | 4, 17, 28, 38 |
| tests/il/verifast-plain/integral_wrong_spec.cpp.golden | 4, 10, 16, 22, 26, 32 |

Samples:
- `constraint type-constraint T std::__1::integral`
- `constraint requires std::__1::floating_point<T>`
- `param 1 x: std::__1::integral auto`

These ten are also the only goldens whose tests include a C++ library header. `tests/il/m3/p13_attributes.c.golden` includes `<stdnoreturn.h>`, in C only.

## 3. Expectations that rest on the library

**Rest on libc++ by name or by design: 13 files, 18 expect lines.** `file:n` is the line that holds the expectation.

| Expect line | Text | Why |
|---|---|---|
| annotations/macro_channel_feature_libcxx.cpp:1, :2 | verified ; native-ok | `_LIBCPP_HARDENING_MODE`, read by libc++ only in directives |
| annotations/negative/macro_channel_feature_libcxx_wrong.cpp:1 | error postcondition @ L14 | its twin |
| annotations/macro_channel_libcxx_nested_ok.cpp:1, :2 | verified ; native-ok | the same macro before `<vector>` |
| annotations/negative/macro_channel_libcxx_nested.cpp:1 | PMS @ L9 | `_LIBCPP_VERBOSE_ABORT`, expanded inside libc++ |
| annotations/negative/macro_channel_libcxx_code.cpp:1 | PMS @ L7 | `_LIBCPP_OVERRIDABLE_FUNC_VIS`, used by libc++'s `<new>` |
| annotations/negative/config_read_cpp_libcpp_version.cpp:1 | CMR @ L8 | reads `_LIBCPP_VERSION` |
| annotations/negative/config_read_cpp_libcpp_clang_ver.cpp:1 | CMR @ L8 | `_LIBCPP_CLANG_VER`, refused because its body reads a configuration macro |
| annotations/negative/config_read_cpp_isascii.cpp:1 | CMR @ L13 | comment: libc++ suppresses the `isascii` that glibc defines |
| annotations/negative/pp_system_macro_libcxx.cpp:1 | PSC @ L12 | `_LIBCPP_PUSH_MACROS` holds a `_Pragma` |
| annotations/negative/pp_lone_quote_relex.cpp:1 to :3 | PSC @ L10, L18, L22 | text holds `_LIBCPP_PUSH_MACROS` and `_LIBCPP_POP_MACROS`; the comment gives the paste and the lone `'` as the causes |
| scalar/negative/reject_mode_query_names.cpp:3 [L] | UE @ L34 | calls `std::__libcpp_is_constant_evaluated()` |
| scalar/negative/reject_mode_query_names.cpp:9 [L] | UE @ L63 | calls `std::__is_valid_range`; neither name occurs in libstdc++ 15 or 16 |
| edg-smoke/libcxx_headers.cpp:1 | frontend-ok | smoke test of libc++'s headers |
| edg-smoke/libcxx_headers_cerastes_fe.cpp:1 | frontend-warning @ L57 | the same, and aims at libc++'s vectorized algorithms |

**The comment states a libc++ fact; the outcome is not worded around it:**
- vlibc/array_shim.cpp and negative/array_shim_post.cpp: "libc++'s `<array>` includes `<stdlib.h>`, which reaches the shim". libstdc++ 15's `<array>` does not include it directly, nor do the 18 or so headers below it that I checked.
- annotations/negative/macro_channel_stdio_body_cxx.cpp: "`<cstdio>`, libc++'s wrapper".
- scalar/negative/reject_library_class_sizeof_wrong.cpp [L]: the refusal of question 1615. Comments give 32 (libstdc++) and 24 (libc++).
- scalar/negative/reject_constant_*_wrong.cpp [L], nine of the ten files: "the front end computes 2; g++ 16, clang 21 and libc++ compute 1".
- Mentions only: memory/pragma_operator_system_operand.c, vlibc/negative/string_macro_return_identity.c, annotations/macro_channel_feature_posix.c, scalar/config_names_in_comments_and_strings.c, edg-smoke/hello.cpp.

**`platform:` tags:** 71 files carry one. With a C++ library header there are six, all linux: macro_channel_libcxx_nested_ok, config_read_cpp_isascii, config_read_cpp_libcpp_clang_ver, macro_channel_libcxx_code, macro_channel_libcxx_nested, macro_channel_stdio_body_cxx.

## 4. Rules most exposed

**(a) Record 0020's amendment.** The expect lines are in 1b.
- `reject_constant_*` (10 files, 63 lines) use the value of `string_view::compare`. In constant evaluation libstdc++ runs its own loop and returns -1, 0 or 1 (`bits/char_traits.h:368-380`).
- `reject_mode_query_{contract,dropped_bound_wrong,names}` and the three `reject_statement_expression_*` files add `string_view("").find('a') * 0` so that the front end drops the bound.
- `reject_array_bound_*`: `std::accumulate` in five files, `std::gcd` in two. Four carry the ICE warning.
- `sizeof` of library names: `std::string` (refused, three lines), `std::array<char, 4>` (UT, for its template argument), `std::tm` (56, accepted), `std::size_t` (8, accepted). There is no `alignof(std::...)`.
- No C++ library header, so outside the 121: array_bound_accepted_forms, constant_front_end_made_{c,designators,values,zeros}, constant_written_sizeof_tm, statement_expression_* and their twins.

**(b) Configuration macros.** No test uses `__GLIBCXX__`, `_GLIBCXX_*` or `__cpp_lib_*`.
- In `annotations/negative/`, with no library header, all CMR @ L7: config_read_cpp_{exceptions,gxx_rtti,has_builtin,has_cpp_attribute,has_feature,raw_string}.cpp.
- `__has_include` naming a C++ header: memory/negative/lit_reject_has_include_cxx.cpp (`<cstddef>`, UE @ L8). memory/lit_has_include_system.cpp relies on `<string>`'s own use of it.
- Dual-mode tests that read `<stdlib.h>`, all linux, all CMR @ L8: scalar/negative/config_read_{tainted_has_builtin,tainted_ifdef,tainted_prereq,through_system_macro}.c.

**(c) Pragma and system-header tests.**
- With a C++ library header: mode_query_system_headers and its twin, pp_system_macro_libcxx, pp_lone_quote_relex.
- The other tests with a pragma or system-header name use `sysfix_*` fixtures, test headers or C headers.
- Program macros met inside C headers in C++ mode, all PMS @ L7 unless noted:
  - annotations/negative/macro_channel_{argcount,decl_body_own,decl_only,erase_nonnull,keyword_const,nested_attribute,rename_single,stdio_body}.c (`<stdio.h>`), macro_channel_paste_sinf.c (`<math.h>`), macro_channel_predefined_text.c (`<stddef.h>`)
  - macro_channel_contract_own_cxx.cpp @ L8, macro_channel_redefined.c @ L9
  - macro_channel_user_header.c @ tests/annotations/headers/macro_channel_inject.h:L5
  - vlibc/negative/string_macro_return_identity.c @ L6
  - doc/modules/ROOT/examples/verifying/macro_in_system_file_rejected.c @ L11

**(d) Library functions and names called.**
- `std::max` 2, `std::numeric_limits` 2, `std::is_constant_evaluated` 6 (one only in comments and strings), `std::accumulate` 5, `std::gcd` 2, `std::string_view` 16, `std::mem*`/`str*` 23.
- `std::exit`, `abort`, `_Exit`, `malloc`, `calloc`, `free` through `<cstdlib>`: noreturn_std_exit(+_post), reject_noreturn_main, cstdlib_std_exit(+_post), malloc_cstdlib(+_double_free). The first two and last four rest on the contracts of the shim.
- `std::terminate`: reject_terminate.
- vlibc/abs_user_contract.cpp (V ; N) and negative/abs_user_contract_post.cpp (error postcondition @ L16) redeclare `abs` after `<stdlib.h>`. libstdc++ has `using std::abs;` there.
- `std::move` occurs only as the program's own, with no library header: memory/std_namespace_near.cpp (V ; N), negative/std_namespace_near_wrong.cpp (error check @ L19), negative/std_namespace_move.cpp (UD @ L10).
- Not used by any test: `std::forward`, `swap`, `min`, `abs`, `addressof`, `launder`, `byte`, `nullptr_t`, `initializer_list`, and `<=>` in code.

**(e) `native-ok` with a C++ library header: 28 files.** They are the 24 `V ; N` rows of 1b, plus requires_on_typedef, fnptr_ct_names, fnptr_ct_spellings_cpp, assert_cassert, static_assert_sizeof_size_t and constant_written_literals from 1a, less none.

<!-- next assistant text -->

 Correction to that last line: it is **22** rows of 1b plus those six of 1a. A second correction, to section 3: **79** files carry a `platform:` tag, not 71 (hand count of the list). The six with a C++ library header are right.

On native builds: `run_tests.py` passes no `-stdlib` flag, and `scripts/bootstrap.sh:456` notes that clang's default on Linux is libstdc++. So the native half of these tests is already built with libstdc++.

## 5. Scripts and fixtures

**scripts/testdata:** no fixture includes a C++ library header. Only `system_fixture/include/sysfix_pragma_operand.h:1-2` mentions libc++ (it copies the form of `_LIBCPP_CLANG_DIAGNOSTIC_IGNORED`).

**scripts/test_run_tests.py:**
- **20240-20249**, `test_a_system_headers_own_events_are_accepted_beside_the_programs`: includes `<vector>` and requires at least one accepted `_Pragma` event from the library. libstdc++ 15 and 16 contain no `_Pragma` (I left out pstl, parallel and experimental/simd).
- 19845-19860, `GUARD_DEFINES`: defines `_LIBCPP_STDLIB_H`. libstdc++'s guard is `_GLIBCXX_STDLIB_H`.
- 5915, 5918, 5966-5969: pin the text of `ci-linux.sh`, which requires libc++ in the include directories and **refuses libstdc++**. The mutation rows are 7982, 7993, 8012-8013 and 8017.
- 23732-23745, `system_directory_of`: its comment names `usr/include/c++/v1`.
- 1521-1523: uses `tests/il/g1/check1_inc.cpp` and its golden by path.
- 4056, 4275-4277, 13523: programs with `<cstdio>`.
- 13839-13840: sample walker lines with `std::integral`, without `__1`.
- 3553-3581, 3663, 9868-9955: documentation markup only.

**scripts/test_object_identity.py:** 14, 115-124 (`uses_libcxx`), 141-142, 152-156, 169-172, 528. These rows depend on the host compiler's library, not on what cerastes reads.

**scripts/test_mutate.py:** 3447 and 3458 use `<cassert>`.

**Other scripts that set or check libc++:** `bootstrap.sh:26, 60, 280, 453-465`, `ci-linux.sh:9, 85, 89, 154-157`, `ci_toolchains.toml:18`; comments in `cpfe.sh:6`, `cerastes-fe.sh:7`, `run_tests.py:198`.

## Beside the request: pages that say cerastes reads libc++
- `doc/modules/ROOT/pages/verifying.adoc`: 1370, 1589-1590, 1641, 1671, 2014-2019 (modified in LIVE)
- `installation.adoc`: 45-51, 296-312
- `dev/testing.adoc`: 207, 260
- `dev/building.adoc`: 43, 75
- `tests/README.md`: 764
- `tests/mutants-equivalent.txt`: 12 rows name `tests/scalar/noreturn_std_exit.cpp`, the only one of the 121 files listed there

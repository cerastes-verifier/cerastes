# Part V2: the test list (test-mutator-6 began it, test-mutator-8 finished it; 2026-12-16)

Record 0075 item 15 (vlibc's own sources verified; `--cerastes_verify_selftest=vlibc_source_fixture`). All files exist; nothing has been run (write-only phase: audit V2 running). Twins are directly in `tests/vlibc/negative/` (the option's compiled-in directory) and name `tests/vlibc/string_src.c` as their `// twin:`; each is `// mode: c23` with a `// c-only:` line (libvlibc is C) and, but for the two marked N, `// verify-options: --cerastes_verify_selftest=vlibc_source_fixture`. Every row was probed without Silicon on frozen/v2p (the regeneration hook, `build/m4.6/s3/test-mutator-6/probe.sh`; log `build/m4.6/s3/test-mutator-8/probe2.log`); the `error` rows reach the Silicon stage only (exit 3 under the hook): their line is where the Viper's row sits, to be confirmed by the first real run.

## Must-verify
| file | what |
|---|---|
| string_src.c | `#include <../src/string.c>`: all six bodies and the helpers verified against the header's contracts (c23, native-ok) |

## One seeded fault per body (fail fast; `error`)
| file | body | fault | expect |
|---|---|---|---|
| string_src_strlen_zero_length.c | strlen | loop also runs at i == 0 | error invariant-preserved @ L16 |
| string_src_memcpy_first_byte.c | memcpy | copies src[0] every iteration | error invariant-preserved @ L19 |
| string_src_memset_store_first_zero.c | memset | also stores 0 at s[0] | error invariant-preserved @ L35 |
| string_src_strcpy_terminator_first.c | strcpy | terminator stored at dest[0] | error postcondition @ L25 |
| string_src_memcmp_measure_increases.c | memcmp | measure `i` instead of `__n - i` (a fault in its invariant or result does not finish: seeded in the measure) | error termination @ L19 |
| string_src_strcmp_no_terminator_test.c | strcmp | loop does not stop at the terminator | error invariant-preserved @ L16 |
| string_src_memcpy_return_end.c | memcpy | returns `dest + __n`: accepted as a byte pointer, `__r == __dest` fails | error postcondition @ L27 |

## The path rule and the definition rules (`rejected`, no Silicon)
| file | rule (design) | expect |
|---|---|---|
| string_src_user_strlen.c (N) | exact body in a user file, no option: a user's definition (0048 item 5) | rejected cerastes-annotation_reserved_library @ L10 |
| string_src_hash_line.c (N) | a `#line` naming vlibc's src/string.c does not make a user file a source (1.3): two errors, the second under the name the directive gave | rejected cerastes-line_directive_in_verify @ L12, annotation_reserved_library @ third_party/vlibc/src/string.c:L1 |
| string_src_cxx_strlen.cpp | C++ unit (1.2): "verified only as C" | rejected annotation_reserved_library @ L10 |
| string_src_std_strlen.c | a standard name defined, even in a source (1.2) | rejected annotation_reserved_library @ L11 |
| string_src_inline_strlen.c | `inline` own name (1.2 item 5) | rejected annotation_reserved_library @ L11 |
| string_src_static_strlen.c | `static`: EDG's linkage conflict with the header | rejected linkage_conflict @ L12 (+ frontend-warning declared_but_not_referenced @ L12) |
| string_src_repeat_strlen.c | a contract repeated differently (2.2): EDG's #3607 | rejected attr_redeclaration_mismatch @ L11 |
| string_src_no_header_strlen.c | no header before the definition (2.2: vacuity) | rejected annotation_reserved_library @ L10 |
| string_src_memset_repeat_marker.c | `CERASTES_MUST_INIT` repeated on a parameter (2.2, refusal 4) | rejected annotation_reserved_library @ L11 |
| string_src_macro_over_contract.c | a macro (`#define __s __s`) over a contract identifier (1.3) | rejected annotation_macro_changed @ L9 |
| string_src_malloc_definition.c / string_src_free_definition.c | an (A)/(D) routine defined (2.4, refusal 6) | rejected unsupported_declaration @ L11 |
| string_src_memcpy_twice.c | a second conversion of `__dest` (2.5 (i)) | rejected byte_range @ L16 (+ frontend-warning declared_but_not_referenced @ L16) |
| string_src_memset_unsigned_char.c | conversion to `unsigned char *` (2.5 (i)) | rejected byte_range @ L13 |
| string_src_memset_int_pointer.c | conversion to `int *` (2.5 (i)) | rejected byte_range @ L13 |
| string_src_memcpy_drop_const.c | `const void *` converted to `char *` (2.5 (i)) | rejected byte_range @ L14 |
| string_src_memcpy_return_const.c | returning `const char *` as the `void *` result (2.5 (ii)) | rejected byte_range @ L27 |
| string_src_memcpy_compare_null.c | `__dest == 0` (2.5 (iii)) | rejected byte_range @ L16 |
| string_src_memcpy_discard_parameter.c | `(void)__src;` (2.5 (iii)) | rejected byte_range @ L16 |
| string_src_memset_invariant_names_parameter.c | the parameter named in a loop invariant (2.5 (iii)) | rejected byte_range @ L35 |
| string_src_memcpy_address_of_parameter.c | `&__dest` (2.5): byte_range at the parameter, unsupported_type at the `&` (one cause, two lines) | rejected byte_range @ L12, unsupported_type @ L17 |

## The option itself (not expressible as a harness test: driver refusal, exit 2, no category)
`VlibcSourceFixtureTests` in `scripts/test_run_tests.py` (real driver, no Silicon): a file outside the directory (one level up, a copy elsewhere, a symlink to a twin, `..` and bare-name paths); the same run without the option; the option additive to the regeneration hook in both orders; C++ unit; every twin names the option exactly once (but the two N files).

## Redundant or not pinned (say why)
- `volatile` added in the conversion: not reachable as a `byte_range` pin (a `volatile char *` local is refused earlier as `unsupported_type` at its declaration: probed); the qualifier branch is covered by the `unsigned char`/`int *` rows only for the type test. Survivor candidate for the Silicon mutation check if the encoder's qualifier test is mutated; no twin can reach it without an unsupported type.
- The success line's `self-test hook vlibc_source_fixture` note: printed only on a `verified` run, and no file in the directory may end verified (every twin is faulted), so no test can pin it. Not pinned.
- A contract repeated token for token (accepted: EDG discards it) needs a verified run to show; it would end `error` for another reason. Not pinned.

## Added after Audit V2 (test-mutator-8, report 3; generator `build/m4.6/s3/test-mutator-8/gen_audit.py`)
Section 11 of the audit (S4), S1 and S2/B1. Files in `tests/vlibc/negative/`: string_src_forms_{return_parameter,implicit_conversion,two_returns,repeat_contract,call_defined}.c (accepted forms, each with one seeded fault: the one `error`), string_src_must_init_read_before_store.c, string_src_recursive_no_measure.c, user_tree/src/string.c and string_src_user_tree_included.c, string_src_macro_user_expands_definition.c, string_src_memset_{sizeof_parameter,sizeof_dereference,sizeof_conversion,alignof_typeof}.c (S1, pre-registered), string_src_macro_{glue_inject_right_strlen,glue_inject_wrong_memcmp_helpers_true,return_twin}.c (B1/S2, pre-registered: tag `program_macro_in_system_file`, not in diagnostics.def yet, so their headers are errors until it lands, as test-mutator-9's are).

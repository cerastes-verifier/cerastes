// expect: rejected cerastes-unsupported_expression @ L10
// expect: frontend-warning has_include_next_in_primary_source_file @ L10
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: `__has_include_next` formed by pasting (`H(include_next)`) in the primary file: refused at the #if, both modes; the front end also warns that `__has_include_next` is used in the primary source file (#2525-D, the same line, as lit_reject_has_include_next.c)
// Expectation from the side session's probe r4.c (the warning and the refusal at the #if line on side-has-include's build; on the base only the warning), written before this test's first run
#include <cerastes.h>
#include <stddef.h>
#define H(x) __has_##x
#if H(include_next)(<stddef.h>)  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif

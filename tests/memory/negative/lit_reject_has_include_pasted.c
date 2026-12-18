// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: `__has_include` that a macro of the program forms by pasting (`#define H(x) __has_##x`, then `H(include)`) is evaluated by the front end, so the branch would depend on whether a file exists where cerastes runs; the scan of written tokens (item 10 (h)) cannot see it, the front end's macro invocation records do. Refused at the line that evaluates it (the #if), tag cerastes-unsupported_expression, both modes; not at the #define (nothing is evaluated there)
// Expectation from the side session's probe r1.c (refused at the #if line on side-has-include's build; verified with Silicon on the base cfe85aa1), written before this test's first run
#include <cerastes.h>
#include <stddef.h>
#define H(x) __has_##x
#if H(include)("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif

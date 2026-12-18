// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: the operator formed by a general paste whose pieces come from the arguments (`CAT(__has_, include)`): the formed name's record places it in the argument text, the evaluation at the #if: refused at that line, both modes
// Expectation from the side session's probe r2.c (refused at the #if line on side-has-include's build; accepted on the base), written before this test's first run
#include <cerastes.h>
#include <stddef.h>
#define CAT(a, b) a##b
#if CAT(__has_, include)(<stddef.h>)  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif

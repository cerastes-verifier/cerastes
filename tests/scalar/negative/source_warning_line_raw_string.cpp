// expect: rejected cerastes-ambiguous_source_text @ L9
// expect: frontend-warning warning_directive @ L9
// mode: c++20
// twin: tests/scalar/source_warning_comment_closed.c
// Pins: (1) a raw string opener on a live `#warning` line: clang reads the rest of the line as raw text, the front end a raw string literal over the lines
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and the record's table, part (1), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#warning R"(
#define SEEN 1
#define Z )"
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}

// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_comment_closed.c
// Pins: (2) a `<` that is not the first token of an `#include` line, here after a macro that expands to nothing: clang reads one header name there and expands nothing in it, so with `#define` names in it clang includes another file than the front end and gcc. With `<stddef.h>` the three agree (fail closed)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and Audit A (session 11, B3), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#define EMPTY
#include EMPTY <stddef.h>
#define SEEN 1

#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

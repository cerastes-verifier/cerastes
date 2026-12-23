// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_comment_before_directive.c
// Pins: (5) a `#` first on its line after the end of a comment that began after a token: the front end takes it for a directive, gcc and clang do not (SEEN is 0 for them and 1 for the front end: a wrong program with no macro)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (5) and the orchestrator's v1.c, before the build with the rule exists: one error at line 10.
#include <cerastes.h>

#if 0
x /*
*/ #else
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_after_string.cpp
// Pins: (4b) a raw string's prefix right after a literal's closing quote: clang reads a raw string literal in a skipped group (SEEN is 0), the front end and gcc a literal's suffix (SEEN is 1)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4b) and M4.6 session 11's il-analyst report 1 (H3), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
'a'R"(
#endif
#define SEEN 1
#if 0
//)"
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

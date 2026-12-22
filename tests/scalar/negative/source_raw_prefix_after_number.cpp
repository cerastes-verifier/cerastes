// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_after_string.cpp
// Pins: (4b) a raw string's prefix right after a number: the three end the number in different places
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4b) and the orchestrator's f4.cpp, before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
1p+R"(" /* )"
#endif
#define SEEN 1
#if 0
*/
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

// expect: rejected cerastes-ambiguous_source_text @ L9
// expect: frontend-warning warning_directive @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_after_string.cpp
// Pins: (4c) a raw string's prefix that no delimiter and `(` follow (`R""(`): the front end and gcc read a raw string over the lines (SEEN is 1), clang++ reads the `#warning` line as raw text (SEEN is 0)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and M4.6 session 11's il-analyst report 1 (H4), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#warning R""(
#define SEEN 0
//)""
#ifndef SEEN
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

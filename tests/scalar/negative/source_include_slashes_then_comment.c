// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_comment_closed.c
// Pins: (1) `//` in a header name on a skipped `#include` line: gcc reads a header name and opens a comment (SEEN is 0), the front end and clang read a line comment (SEEN is 1)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and A3's q02_skipped_include.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#include <a//b> /*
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

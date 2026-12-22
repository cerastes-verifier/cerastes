// expect: rejected cerastes-ambiguous_source_text @ L9
// expect: frontend-warning warning_directive @ L9
// mode: c23, c++20
// twin: tests/scalar/source_warning_comment_closed.c
// Pins: (1) a comment opener on a live `#warning` line: clang reads the rest of the line as raw text (SEEN is 1), the front end and gcc open a comment that takes the definition (SEEN is 0, so `r == 0` was proved of a program that returns 1 with clang)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and A3's w1b_warning.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#warning hello /*
#define SEEN 1
#define Z */
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}

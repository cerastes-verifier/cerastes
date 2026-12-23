// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// twin: tests/scalar/source_crlf_line_ends.c
// Pins: (3) a carriage return that no newline follows: gcc and clang end a line there (SEEN is 1), the front end does not (the definition stays in the comment and `r == 0` was proved). The file holds the byte: `.gitattributes` keeps it, scripts/test_run_tests.py checks it
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (3) and A3's cr2_nomacro.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 8.
#include <cerastes.h>

// x#define SEEN 1
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}

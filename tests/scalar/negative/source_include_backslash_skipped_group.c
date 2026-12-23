// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_include_forward_slash_skipped_group.c
// Pins: (2) a backslash in a quoted header name, in a skipped group: the front end and gcc end the name at the next quote, clang reads an escape, so the two include different files (the live case, with the two files, is in scripts/test_run_tests.py: a checkout on Windows cannot hold a file with a backslash in its name)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (2) and A3's w2_qheader.c (internal/pending/m4.6/s10/audits/probes-a3.tar.gz), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#include "a\"b"
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

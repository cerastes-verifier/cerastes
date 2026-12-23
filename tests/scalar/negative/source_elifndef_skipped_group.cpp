// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/scalar/source_elifndef_skipped_group.c
// Pins: (6) `#elifndef` in C++20: g++ passes over it in a skipped group without a word (SEEN is 0), the front end and clang take the branch (SEEN is 1)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (6) and M4.6 session 11's il-analyst report 2 (H5), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#elifndef NOT_DEFINED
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

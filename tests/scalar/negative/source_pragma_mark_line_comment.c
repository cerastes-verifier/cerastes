// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c23, c++20
// twin: tests/scalar/source_warning_comment_closed.c
// Pins: (1) a comment opener on a `#pragma mark` line, in a skipped group (a live `#pragma mark` is an unrecognized pragma already): clang reads the rest of such a line as raw text in live text, and the scan reads every line in every way, so this is refused (fail closed: here the three compilers agree)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (1) and the record's table, part (1), before the build with the rule exists: one error at line 9.
#include <cerastes.h>

#if 0
#pragma mark hello /*
#endif
#define SEEN 1
#if 0
*/
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}

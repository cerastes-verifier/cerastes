// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_holding_splice.cpp
// Pins: (4c) a line splice right before a raw string's closing quote, in a skipped group: the front end ends the string there, gcc and clang undo the splice and go on, so the `/*` of the next line is a comment for the front end alone (SEEN is 0 for it and 1 for them, and `r == 0` was proved)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B1), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#if 0
R"x(a)x\
" /* )x"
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

// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_holding_splice.cpp
// Pins: (4c) a line splice between a raw string's quote and its `(`, in a skipped group, where the front end alone takes it for part of the delimiter: SEEN is 1 for it and 0 for clang (gcc refuses the file), and `r == 1` was proved
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B2), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#if 0
R"\
(" /* )"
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

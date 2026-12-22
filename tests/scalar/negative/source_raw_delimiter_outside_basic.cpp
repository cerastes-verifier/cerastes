// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_holding_splice.cpp
// Pins: (4c) a raw string's delimiter with a character from 0x80 (U+00E9, a letter that may stand in a name), in a skipped group: the front end takes it for a delimiter and clang does not (SEEN is 1 and 0; gcc refuses the file)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B2), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#if 0
R"é(" /* )é"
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

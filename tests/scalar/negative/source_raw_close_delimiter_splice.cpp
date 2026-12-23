// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_holding_splice.cpp
// Pins: the listed limit of (4c): a line splice inside a raw string's closing delimiter is refused too. Here the front end, gcc and clang read it alike, the string goes on past it (SEEN is 1 for all three): fail closed
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B1, b8/close_mid.cpp) with the orchestrator's note that the rule as built refuses it, before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#if 0
R"xy(a)x\
y" /* )xy"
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

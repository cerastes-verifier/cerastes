// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20
// twin: tests/annotations/source_raw_string_holding_splice.cpp
// Pins: (4c) the same in live text, in the argument of a macro that discards it: the front end's SEEN is 1, gcc's and clang's 0
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" part (4c) and Audit A (session 11, B1), before any run of this file with the rule: one error at line 9.
#include <cerastes.h>

#define DROP(x)
DROP(R"x(a)x\
")
#define SEEN 1
DROP("b)x")
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

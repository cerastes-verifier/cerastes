// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_condition_* tests (a rejected twin does not count for the twin rule)
// Pins: (j) a string literal in a macro that no condition reaches stays accepted, also beside one that a condition does reach; so do a `"` in a comment on a `#if` line and the character constant `'"'` in a condition
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j), before any run of this file on a build with the rule: verifies.
#include <cerastes.h>

#define SECOND(a, b) b
#define MESSAGE "x"
#define DROPPED SECOND("y", 1)
#define ONE 1
#if ONE // a "string" in a comment
#define FIRST 1
#endif
#if ONE /* "another" */ && '"' == 34
#define OTHER 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return FIRST + OTHER;
}

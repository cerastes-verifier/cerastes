// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (c) a plain and an `L` character constant stay accepted, on a `#if` line and in the replacement list of a macro. (The macro held a `u` constant before the rule was amended after Audit B: every replacement list is read now, pinned by negative/source_constant_in_unreached_macro.c)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) and the record's (c), before the build with the rule exists: verifies.
#include <cerastes.h>

#define UNIT L'a'
#if 'a' == 97 && L'a' == 97
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterpart is negative/source_defined_string_macro_after_name.c (a rejected twin does not count for the twin rule)
// Pins: (j) the name that a `defined` asks for is not expanded, so a macro that holds a string stays accepted there when the `defined` tests stand first on the line: before its `#define` and after it
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j) and Audit E (session 11, S1 and S2), before any run of this file: verifies.
#include <cerastes.h>

#define LEVEL 1
#if !defined(LOG_FILE)
#define ABSENT 1
#endif
#define LOG_FILE "debug.log"
#if defined(LOG_FILE) && LEVEL > 0
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return ABSENT + SEEN;
}

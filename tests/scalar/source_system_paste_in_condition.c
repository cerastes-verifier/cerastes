// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (f) a system header's pasting macros that do not paste two of their own parameters stay usable in a condition (`UINT64_MAX`, `SIZE_MAX`, `UINT64_C(5)`, `SIZE_MAX == UINT64_MAX`), and so does a program's pasting macro that no `#if` line reaches
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) and the record's (f), before the build with the rule exists: verifies.
#include <stdint.h>
#include <cerastes.h>

#define GLUE(a, b) a##b
#if UINT64_MAX > 0 && SIZE_MAX > 0 && UINT64_C(1) == 1 && UINT64_C(5) == 5 && SIZE_MAX == UINT64_MAX
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int GLUE(va, lue) = SEEN;
  return value;
}

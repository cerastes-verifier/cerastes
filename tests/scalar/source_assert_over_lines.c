// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (b) `assert` over two lines is accepted: the use of `__LINE__` in the system header only passes the number to a function that does not return; `__LINE__` in a comment is no token
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) and the record's (b), before the build with the rule exists: verifies.
#include <assert.h>
#include <cerastes.h>

// __LINE__ in a comment is no token
int f(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x)
{
  assert(x >= 0 &&
         x <= 10);
  return x;
}

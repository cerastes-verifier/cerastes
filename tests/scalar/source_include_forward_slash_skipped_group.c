// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (2) a quoted header name without a backslash stays accepted (a `/` in it, a line comment after it)
// Pre-registered from record 0074 item 18 (M4.6 session 11, question 679), "The rule for them" and session 11's probe of the two header files (decision 0074 item 18 part (2)), before the build with the rule exists: verifies.
#include <cerastes.h>

#if 0
#include "sub/dir/header.h"
#include <sub/dir/header.h>
#include "a.h" // a "quoted name" in a comment
#endif
#define SEEN 1

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

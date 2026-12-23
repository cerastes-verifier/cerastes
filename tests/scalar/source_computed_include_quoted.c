// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests (a rejected twin does not count for the twin rule)
// Pins: (g) a computed `#include` of a name in quotes stays accepted, directly and through a second macro. The literal include is for the harness, which does not read a computed one
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (g) and Audit A (session 11, B4), before any run of this file with the rule: verifies.
#include <cerastes.h>

#define DIRECT "headers/source_computed_include.h"
#include DIRECT
#define NAME "headers/source_computed_include.h"
#define HDR NAME
#include HDR
#include "headers/source_computed_include.h"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return FROM_HEADER;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_system_condition_* tests (a rejected twin does not count for the twin rule)
// Pins: a macro of the program that a system header's own condition reads stays accepted when it passes the rules: `_POSIX_C_SOURCE` with a plain number before a system header; and `_FILE_OFFSET_BITS`, which a condition reads in both languages (in c++20 `_POSIX_C_SOURCE` is replaced before any condition reads it)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (c and f) as amended after Audit B (H2), before any run of this file on a build with the amended rule: verifies.
#define _POSIX_C_SOURCE 200809L
#define _FILE_OFFSET_BITS 64
#include <cerastes.h>
#include <limits.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return INT_MAX > 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterparts are the rejected source_* tests of record 0011 item 4 (a rejected twin does not count for the twin rule)
// Pins: (d) the accepted neighbours, on a `#if` line and in a macro: 2^64 - 1 with a `u` suffix or in hexadecimal or octal, 2^63 in hexadecimal and with a `u` suffix, the decimal 2^63 - 1. (The macro held 2^64 before the rule was amended after Audit B: every replacement list is read now, pinned by negative/source_integer_in_unreached_macro.c)
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) and the record's (d), and Audit A (session 11, N1), before any run of this file with the rule: verifies.
#include <cerastes.h>

#define LARGEST 18446744073709551615u
#if 18446744073709551615u > 0 && 0xffffffffffffffffu > 0 && 01777777777777777777777 > 0 && \
    0x8000000000000000 > 0 && 9223372036854775808u > 0 && -1 < 9223372036854775807
#define SEEN 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}

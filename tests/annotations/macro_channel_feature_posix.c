// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the exemption: `_POSIX_C_SOURCE 200809L` before `<stdio.h>` and `<stdlib.h>` (glibc's <features.h> reads it in `#if (_POSIX_C_SOURCE - 0) >= 200809L`, a directive: exempt), and `_DARWIN_C_SOURCE 1` after it (answer 661: Apple's <stdlib.h> hides `quick_exit` at a bare POSIX level in C++, and Homebrew GCC's libstdc++ <cstdlib> uses it; the same directive-only exemption, a no-op elsewhere). The program verifies: a program macro that a system header expands only in an `#if` or `#elif` directive is the feature-test mechanism, not a channel. The twin is negative/macro_channel_feature_posix_wrong.c (a postcondition one too strong: the same program, verified for real)
// Pre-registered from record 0011 item 4's sub-item ("Exempt") and part-m-encoder.md section 5 item 12 (question 624), before any run on the fix: verifies in both modes (reasoned from the design; the base build verifies the same text)
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
// Apple's <stdlib.h> hides quick_exit at a bare POSIX level in C++, and Homebrew GCC's libstdc++ <cstdlib> uses it: _DARWIN_C_SOURCE lifts the hiding (answer 661)
#ifndef _DARWIN_C_SOURCE
#define _DARWIN_C_SOURCE 1
#endif
#include <stdio.h>
#include <stdlib.h>
#include <cerastes.h>

int small(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x && x <= 5)
{
  if (x > 5) {
    abort();
  }
  return x;
}

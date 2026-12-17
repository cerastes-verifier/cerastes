// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the exemption: `_GNU_SOURCE`, the feature-test macro a program defines before the system headers (glibc's <features.h> expands it only in `#if` and `#ifdef` directives; in C++ the compiler predefines it, so the `#ifndef` skips the `#define`: the C run is the one that defines it, and the native-ok compile of g++ stays quiet), then `<stdio.h>`, `<stdlib.h>` and vlibc's `<string.h>`: the program verifies and `abort`'s trusted contract ends the path of x > 5. The program verifies: a program macro that a system header expands only in an `#if` or `#elif` directive is the feature-test mechanism, not a channel. The twin is negative/macro_channel_feature_gnu_source_wrong.c (a postcondition one too strong: the same program, verified for real)
// Pre-registered from record 0011 item 4's sub-item ("Exempt") and part-m-encoder.md section 5 item 12 (question 624), before any run on the fix: verifies in both modes (reasoned from the design; the base build verifies the same text)
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the exemption: `_FILE_OFFSET_BITS 64` before `<stdio.h>` and `<stdlib.h>` (glibc reads it in `#if` and `#ifdef` directives only). The program verifies: a program macro that a system header expands only in an `#if` or `#elif` directive is the feature-test mechanism, not a channel. The twin is negative/macro_channel_feature_file_offset_wrong.c (a postcondition one too strong: the same program, verified for real)
// Pre-registered from record 0011 item 4's sub-item ("Exempt") and part-m-encoder.md section 5 item 12 (question 624), before any run on the fix: verifies in both modes (reasoned from the design; the base build verifies the same text)
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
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

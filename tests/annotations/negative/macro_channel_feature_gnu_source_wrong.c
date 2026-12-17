// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/annotations/macro_channel_feature_gnu_source.c
// Pins: 0011 item 4 (question 624): the feature-macro positive with ONE seeded fault, a postcondition (`x <= 4`) that fails for x == 5: the verifier really checked the body under the feature macro, so the positive's verdict is not a refusal turned into silence
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 12 (question 624), before any run on the fix: `error postcondition` at the return (the path of x == 5 reaches it with r == 5)
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cerastes.h>

int small(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x && x <= 4)
{
  if (x > 5) {
    abort();
  }
  return x;  // <- here
}

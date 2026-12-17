// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20
// twin: tests/annotations/macro_channel_feature_posix.c
// Pins: 0011 item 4 (question 624): an object-like macro named like a KEYWORD that expands to nothing (`#define const`, the habit of a pre-C89 code base), defined before `<stdio.h>`, whose declarations use `const` throughout: undefined in C23 7.1.2 and refused at the `#define`. It is also the doc example's program (doc/modules/ROOT/examples/verifying/macro_in_system_file_rejected.c)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define const  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

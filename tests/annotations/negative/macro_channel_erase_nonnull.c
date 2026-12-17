// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_gnu_source.c
// Pins: 0011 item 4 (question 624; probe d01): a macro that expands to NOTHING (`__nonnull(x)`, which glibc's <sys/cdefs.h> guards with `#ifndef __nonnull` and uses 54 times in <stdio.h>) leaves no token and no position in the IL, so only the front end's invocation record (MACRO_INVOCATION_TREE_IN_IL) sees it. It changes what the header says (the `nonnull` attributes vanish). Refused at the `#define`. Linux: the macro is glibc's
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define __nonnull(x)  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_rename_single_after.c
// Pins: 0011 item 4 (question 624; Audit M item 5 (d)): a macro that only renames one token (`#define __stream __strm`, object-like, one token in its replacement list, no body to inject) before `<stdio.h>`, whose prototypes name their parameters `__stream`. The rule refuses it as any other invocation from a trusted file (it does not judge the replacement). Refused at the program's `#define`. Linux: glibc's parameter names. The twin is macro_channel_rename_single_after.c
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((d)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`
#include <cerastes.h>
#define __stream __strm  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

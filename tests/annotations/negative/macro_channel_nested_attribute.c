// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_gnu_source.c
// Pins: 0011 item 4 (question 624; the nested case, the builder's shape): `#define __attribute__(x)` (a function-like macro named like the compiler's attribute keyword, erasing every attribute) before `<stdio.h>`: glibc's <sys/cdefs.h> writes `__attribute__` in the replacement lists of its own macros (`__THROW`, `__attribute_nonnull__`, ...), so the program's macro is invoked from a system macro's body (cdefs.h line 79) and is refused at the program's `#define`. Linux: glibc's text
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define __attribute__(x)  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

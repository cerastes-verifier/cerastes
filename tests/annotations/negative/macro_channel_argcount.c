// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_argcount_after.c
// Pins: 0011 item 4 (question 624; Audit M item 5 (e)): a function-like macro named `putchar` with TWO parameters, where `<stdio.h>` invokes `putchar` with the one of its declarator. The invocation record exists although the call is malformed; the rule refuses at the program's `#define` (it is not the front end's own error). Linux: glibc's text. The twin is macro_channel_argcount_after.c
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((e)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`
#include <cerastes.h>
#define putchar(a, b) putchar(a); int lie(int x) CERASTES_ENSURES(r, r == 1); extern int zz(int q)  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

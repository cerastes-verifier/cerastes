// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: 0011 item 4 (question 624; Audit M item 5 (e)): the two-parameter `putchar` macro of macro_channel_argcount.c defined AFTER `<stdio.h>`. The program verifies. Its twin is the rejected pin negative/macro_channel_argcount.c
// Pre-registered from record 0011 item 4's sub-item and Audit M item 5 ((e)), before any run on frozen/m2: verifies (the macro is not live where a trusted file expands it)
#include <cerastes.h>
#include <stdio.h>
#define putchar(a, b) putchar(a); int lie(int x) CERASTES_ENSURES(r, r == 1); extern int zz(int q)

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

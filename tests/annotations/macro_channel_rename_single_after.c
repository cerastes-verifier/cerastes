// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: 0011 item 4 (question 624; Audit M item 5 (d)): the renaming macro of macro_channel_rename_single.c defined AFTER `<stdio.h>`: nothing expands it. The program verifies. Its twin is the rejected pin negative/macro_channel_rename_single.c
// Pre-registered from record 0011 item 4's sub-item and Audit M item 5 ((d)), before any run on frozen/m2: verifies (the macro is not live where a trusted file expands it)
#include <cerastes.h>
#include <stdio.h>
#define __stream __strm

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

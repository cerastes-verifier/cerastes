// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail counterpart is the rejected sysroute_twice.c (a rejected twin does not count for the twin rule); the program has no encoding rule of its own: it shows that reading the same header twice by quotes is unchanged
// Pins: 0011 item 4 (question 628): the twin of sysroute_twice.c: the same header read twice by quotes is the program's own file both times and verifies
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule: verified, an unchanged verdict
#include <cerastes.h>

#include "headers/sysroute_twice.h"
#include "headers/sysroute_twice.h"

int use(sysroute_word x)
    CERASTES_REQUIRES(x >= 0 && x < 1000)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

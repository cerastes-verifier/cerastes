// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 628): the twin of sysroute_free.c: the same header, included by quotes, is the program's own file and verifies; the rule is the route, not the header's text
// Pre-registered from decision 0011 item 4's sub-item "No program file read as a system file" (question 628), before the rule: verified (the header's body and contract are checked as before); an unchanged verdict, the quoted include is not flagged by the front end
#include <cerastes.h>

#include "headers/sysroute_free.h"

int use(int x)
    CERASTES_REQUIRES(x >= 0 && x < 500)
    CERASTES_ENSURES(r, r == x + 2)
{
  return sysroute_inc(sysroute_inc(x));
}

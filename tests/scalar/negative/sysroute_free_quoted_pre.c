// expect: error precondition @ L14
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the quoted include of the header is verified as the program's: a call that can break the header's precondition is an error at the call (x == -1), as for any user header
// Pre-registered from decision 0011 item 4 (question 628), before the rule: error precondition at the first call, an unchanged verdict; the error twin of sysroute_free_quoted.c (the rule's refusals are `rejected`, which does not count as an error twin)
#include <cerastes.h>

#include "../headers/sysroute_free.h"

int use(int x)
    CERASTES_REQUIRES(x >= -1 && x < 500)
    CERASTES_ENSURES(r, r == x + 2)
{
  return sysroute_inc(sysroute_inc(x));
}

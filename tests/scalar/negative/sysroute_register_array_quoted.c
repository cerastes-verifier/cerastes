// expect: rejected address_of_register_variable @ tests/scalar/headers/sysroute_register_array.h:L7
// mode: c23
// c-only: in C++ a register declaration is the front end's error #2798
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the quoted twin of sysroute_register_array.c: the same header included with quotes is the program's own file, and the front end's own refusal (address_of_register_variable) reaches the user at the header's line; the route test shows the same header refused for its route
// Pre-registered from decision 0011 item 4 and the driver's --diag_error list (#1162, #1828, #1422, #138), before the rule: an unchanged verdict, the front end's address_of_register_variable in the header
#include <cerastes.h>

#include "../headers/sysroute_register_array.h"

int use(int x)
{
  return x;
}

// expect: rejected multi_char_literal @ tests/scalar/headers/sysroute_multichar.h:L6
// mode: c23, c++20
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the quoted twin of sysroute_multichar.c: the same header included with quotes is the program's own file, and the front end's own refusal (multi_char_literal) reaches the user at the header's line; the route test shows the same header refused for its route
// Pre-registered from decision 0011 item 4 and the driver's --diag_error list (#1162, #1828, #1422, #138), before the rule: an unchanged verdict, the front end's multi_char_literal in the header
#include <cerastes.h>

#include "../headers/sysroute_multichar.h"

int use(int x)
{
  return x;
}

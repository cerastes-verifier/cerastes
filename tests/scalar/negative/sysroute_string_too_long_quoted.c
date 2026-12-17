// expect: rejected excess_characters_in_literal_ignored @ tests/scalar/headers/sysroute_string_too_long.h:L6
// mode: c23
// c-only: in C++ a literal longer than the array is the front end's hard error #144
// twin: tests/scalar/sysroute_free_quoted.c
// Pins: 0011 item 4 (question 628): the quoted twin of sysroute_string_too_long.c: the same header included with quotes is the program's own file, and the front end's own refusal (excess_characters_in_literal_ignored) reaches the user at the header's line; the route test shows the same header refused for its route
// Pre-registered from decision 0011 item 4 and the driver's --diag_error list (#1162, #1828, #1422, #138), before the rule: an unchanged verdict, the front end's excess_characters_in_literal_ignored in the header
#include <cerastes.h>

#include "../headers/sysroute_string_too_long.h"

int use(int x)
{
  return x;
}

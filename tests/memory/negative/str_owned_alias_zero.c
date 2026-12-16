// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/str_owned_calls_strlen.c
// Pins: 0075 item 3 (a way to change the length): a zero stored through an alias q = s + 1 under 1 < strlen(s)
// Pre-registered from record 0075 item 3 (Part B), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>

void alias_zero(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && 1 < cerastes_strlen(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  char *q = s + 1;
  q[0] = 0;
}  // <- here

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a macro of a quoted program header (a user header is a file the program verifies): the literal's spelling is quoted text in that header, so it is accepted at a string argument, adjacent literals included
// Pre-registered from record 0075 items 8 and 10 (question 637) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include "headers/lit_msg.h"
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t header_length(void)
    CERASTES_ENSURES(r, r == 11)
{
  return my_strlen(HEADER_MSG);
}

size_t pair_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(HEADER_PAIR);
}

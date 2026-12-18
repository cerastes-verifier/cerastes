// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_header.c
// Pins: the length of a header macro's literal is claimed to be 12
// Pre-registered from record 0075 items 8 and 10 (question 637) (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
#include "../headers/lit_msg.h"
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
    CERASTES_ENSURES(r, r == 12)
{
  return my_strlen(HEADER_MSG);  // <- here
}

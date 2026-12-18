// expect: rejected cerastes-string @ L23
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_arg.c
// Pins: __TIME__ as a string argument: a fact of cerastes's own run (no written position), refused at the value site as at Part A's array initializer (char_reject_macro_time.c)
// Pre-registered from record 0075 items 8 and 10 (question 637; Audit A's B1) (Part C1), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>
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

size_t t_length(void)
{
  return my_strlen(__TIME__);  // <- here
}

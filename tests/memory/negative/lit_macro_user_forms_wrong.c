// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_forms.c
// Pins: the length of OUTER (through another macro of the file) is claimed to be 4
// Pre-registered from record 0075 items 8 and 10 (question 637) (Part C1), before any run: postcondition at the marked line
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

#define INNER "xyz"
#define OUTER INNER
size_t outer_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(OUTER);  // <- here
}

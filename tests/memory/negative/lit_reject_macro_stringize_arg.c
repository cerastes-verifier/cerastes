// expect: rejected cerastes-string @ L24
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_arg.c
// Pins: stringizing: #define STR(x) #x, my_strlen(STR(abc)): the literal's tokens are the argument `abc` (no quotes in the file at that range) and the text test refuses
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

#define STR(x) #x
size_t s_length(void)
{
  return my_strlen(STR(abc));  // <- here
}

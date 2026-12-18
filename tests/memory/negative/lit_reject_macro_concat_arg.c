// expect: rejected cerastes-string @ L25
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_arg.c
// Pins: concatenation across macros: #define CAT(a, b) a b with CAT(MSG, "z"): the literal's range starts in one macro's definition and ends in the use, so it is not one quoted run in one place and is refused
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

#define MSG "hello"
#define CAT(a, b) a b
size_t c_length(void)
{
  return my_strlen(CAT(MSG, "z"));  // <- here
}

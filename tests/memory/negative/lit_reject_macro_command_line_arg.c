// expect: rejected cerastes-string @ L24
// mode: c23, c++20
// verify-options: '-DGREETING="hello"'
// twin: tests/memory/lit_macro_user_arg.c
// Pins: a macro defined on the command line (-DGREETING="hello"): it has no written position in any file, so it is not program text; refused at the value site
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

size_t g_length(void)
{
  return my_strlen(GREETING);  // <- here
}

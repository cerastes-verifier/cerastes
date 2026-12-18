// expect: rejected cerastes-string @ L24
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_arg.c
// Pins: a macro of a system header (<paths.h>'s _PATH_DEVNULL, a literal "/dev/null" on Linux and macOS): the text is quoted, but the file is not one the program verifies; refused at the value site. UNCERTAIN: the include of <paths.h> may meet a front-end diagnostic of its own on some platform
// Pre-registered from record 0075 items 8 and 10 (question 637; Audit A's B1) (Part C1), before any run: rejected cerastes-string at the marked line
#include <paths.h>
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

size_t p_length(void)
{
  return my_strlen(_PATH_DEVNULL);  // <- here
}

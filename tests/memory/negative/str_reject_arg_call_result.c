// expect: rejected cerastes-string @ L30
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 and "Not built" (M8): a call result as a string argument: cerastes cannot tell which buffer holds this string
// Pre-registered from record 0075 item 6 (Part B), before any run: rejected cerastes-string at the marked line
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

char *pick(char *p)
{
  return p;
}

size_t f(void)
{
  char buf[4] = "abc";
  return my_strlen(pick(buf));  // <- here
}

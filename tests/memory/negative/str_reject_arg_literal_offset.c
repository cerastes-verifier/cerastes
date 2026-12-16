// expect: rejected cerastes-string @ L24
// mode: c23, c++20
// twin: tests/memory/str_call_offset.c
// Pins: 0075 item 6 (i), built in Part C (item 8): a pointer into a literal at a constant offset is refused now, naming record 0075 item 8 (M4.6)
// Pre-registered from record 0075 item 6 (i) (Part B), before any run: rejected cerastes-string at the marked line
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

size_t f(void)
{
  return my_strlen("abc" + 1);  // <- here
}

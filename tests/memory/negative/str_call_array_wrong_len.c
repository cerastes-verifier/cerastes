// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (iii): the length of "abc" in a four-element array is claimed to be 4
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: check at the marked line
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

size_t from_array(void)
{
  char buf[4] = "abc";
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 4);  // <- here
  return n;
}

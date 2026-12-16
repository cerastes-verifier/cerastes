// expect: error postcondition @ L34
// mode: c23, c++20
// twin: tests/memory/str_call_walking_pointer.c
// Pins: 0075 item 6 (iv): after the walk my_strlen(q) is 0; the ensures claims 1
// Pre-registered from record 0075 item 6 (iv) (Part B), before any run: postcondition at the marked line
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

size_t at_end(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == 1)
{
  const char *q = s;
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && q == s + i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (*q != 0) {
    q++;
    i++;
  }
  return my_strlen(q);  // <- here
}

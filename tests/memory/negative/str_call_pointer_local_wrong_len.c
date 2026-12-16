// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_local.c
// Pins: 0075 item 6 (iv): for q = buf + 1 of "abc" the length 3 is claimed (it is 2)
// Pre-registered from record 0075 item 6 (iv) (Part B), before any run: check at the marked line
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

size_t via_offset_local(void)
{
  char buf[4] = "abc";
  const char *q = buf + 1;
  size_t n = my_strlen(q);
  CERASTES_CHECK(n == 3);  // <- here
  return n;
}

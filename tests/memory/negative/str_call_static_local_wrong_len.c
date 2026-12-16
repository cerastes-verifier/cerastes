// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/str_call_static_local.c
// Pins: 0075 item 6 (iii): after buf[1] = 0 of a static local array the stale length 3 is claimed (the length is 1)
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

int main(void)
{
  static char buf[4] = "abc";
  buf[1] = 0;
  size_t m = my_strlen(buf);
  CERASTES_CHECK(m == 3);  // <- here
  (void)m;
  return 0;
}

// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/str_ghost_after_write.c
// Pins: 0075 item 6 (Audit B): after buf[2] = 0 the old length 5 is claimed (the ghost is the first zero of the current heap: 2)
// Pre-registered from record 0075 item 6 (Part B), before any run: check at the marked line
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

size_t stale(void)
{
  char buf[6] = {'a', 'b', 'c', 'd', 'e', 0};
  buf[2] = 0;
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 5);  // <- here
  return n;
}

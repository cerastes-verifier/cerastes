// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/str_ghost_after_write.c
// Pins: 0075 item 6 (Audit B, a caller that knows a later zero): buf[5] == 0 and buf[2] == 0 are both known, the length claimed is 5 (the first zero is 2)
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

size_t later(void)
{
  char buf[6] = {'a', 'b', 'c', 'd', 'e', 0};
  buf[2] = 0;
  CERASTES_CHECK(buf[5] == 0 && buf[2] == 0);
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 5);  // <- here
  return n;
}

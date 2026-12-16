// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/str_ghost_after_alias_write.c
// Pins: 0075 item 6 (Audit B): after a write through an alias the old length 3 is claimed (the ghost is the first zero of the current heap: 1)
// Pre-registered from record 0075 item 6 (Part B), before any run: check at the marked line (the twin of the split-out str_ghost_after_alias_write.c)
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

size_t after_alias_write(void)
{
  char buf[4] = "abc";
  char *q = buf;
  q[1] = 0;
  size_t n = my_strlen(q);
  CERASTES_CHECK(n == 3);  // <- here
  return n;
}

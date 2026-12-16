// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/str_ghost_after_restore.c
// Pins: 0075 item 6 (Audit B): after the restoring write the stale length 0 is claimed (the ghost is the first zero of the current heap: 2)
// Pre-registered from record 0075 item 6 (Part B), before any run; the array is 3 bytes (b3 run, time: two string calls on a 6-byte array took 134 s a run at -j 5, 62 s alone): check at the marked line (the twin of the split-out str_ghost_after_restore.c)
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

size_t after_restore(void)
{
  char buf[3] = {'a', 'b', 0};
  buf[0] = 0;
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 0);
  buf[0] = 'a';
  size_t m = my_strlen(buf);
  CERASTES_CHECK(m == 0);  // <- here
  return m;
}

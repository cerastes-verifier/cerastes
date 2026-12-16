// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (Audit B, the ghost is the first zero): a write through an alias between the pointer's formation and the call: the ghost is the first zero of the current heap (1)
// Pre-registered from record 0075 item 6 (Part B), before any run: verifies in both modes. Split out of str_ghost_after_write.c in the b3 run (that file took 156 s a run at -j 5; one caller per file keeps each run short)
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
    CERASTES_ENSURES(r, r == 1)
{
  char buf[4] = "abc";
  char *q = buf;
  q[1] = 0;
  return my_strlen(q);
}

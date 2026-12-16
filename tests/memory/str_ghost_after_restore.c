// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (Audit B, the ghost is the first zero): a write that restores the character: the second call's ghost is the length of the restored string (5)
// Pre-registered from record 0075 item 6 (Part B), before any run; the array is 3 bytes (b3 run, time: two string calls on a 6-byte array took 134 s a run at -j 5, 62 s alone): verifies in both modes. Split out of str_ghost_after_write.c in the b3 run (that file took 156 s a run at -j 5; one caller per file keeps each run short)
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
    CERASTES_ENSURES(r, r == 2)
{
  char buf[3] = {'a', 'b', 0};
  buf[0] = 0;
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 0);
  buf[0] = 'a';
  size_t m = my_strlen(buf);
  (void)n;
  return m;
}

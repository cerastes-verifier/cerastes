// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (Audit B, a write between the argument's evaluation and the call): len(buf, zap(buf)) writes the first byte of the buffer in the second argument, and the call sees the string it holds at the call: the ghost is the first zero then, so n == 0
// Pre-registered from record 0075 item 6 (Part B), before any run (found at the first run of negative/str_ghost_alias_between.c, its twin): verifies in both modes
// (len has a verified body, so the test builds natively)
#include <cerastes.h>
#include <stddef.h>

size_t zap(char *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 4))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 4) && p[0] == 0 && r == 7)
{
  p[0] = 0;
  return 7;
}

size_t len(const char *a, size_t k)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a) && r == cerastes_strlen(a))
{
  size_t i = 0;
  (void)k;
  CERASTES_INVARIANT(i <= cerastes_strlen(a))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0) {
    i++;
  }
  return i;
}

size_t probe(void)
    CERASTES_ENSURES(r, r == 0)
{
  char buf[4] = "abc";
  size_t n = len(buf, zap(buf));
  CERASTES_CHECK(n == 0);
  return n;
}

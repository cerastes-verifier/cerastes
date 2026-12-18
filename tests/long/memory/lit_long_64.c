// expect: verified
// expect: native-ok
// mode: c23, c++20
// timeout: 900
// Pins: a 64-byte literal through main -> f -> g (S61 (b) s61_b_scale64: about 5 s on the workstation, one value row per byte, no limit): g measures it (64) and reads its last byte (108), f and main hold the block through the call edges. LONG TIER (the orchestrator's decision after the first C1 run, M4.6 session 5): 54 s (c++20) to 93 s (c23) a run at -j 5 on the workstation, too slow for the default run (decision 0057's long tier); `timeout: 900` is a ceiling, not a measured need
// Pre-registered from record 0075 items 8 and 18 (S61 (b)'s measured limit) (Part C1), before any run: verifies in both modes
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

int g(void)
    CERASTES_ENSURES(r, r == 108)
{
  size_t n = my_strlen("abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijkl");
  CERASTES_CHECK(n == 64);
  (void)n;
  return "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijkl"[63];
}

int f(void)
    CERASTES_ENSURES(r, r == 108)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 108);
  (void)c;
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a 16-byte literal through main -> f -> g (S61 (b) s61_b_scale16: about 4 s on the workstation, one value row per byte, no limit): g measures it (16) and reads its last byte (112), f and main hold the block through the call edges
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
    CERASTES_ENSURES(r, r == 112)
{
  size_t n = my_strlen("abcdefghijklmnop");
  CERASTES_CHECK(n == 16);
  (void)n;
  return "abcdefghijklmnop"[15];
}

int f(void)
    CERASTES_ENSURES(r, r == 112)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 112);
  (void)c;
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a const char array as a read range argument (chars: the sum of two cells cannot overflow): ends(K, 4) and a sub-range ends(&K[1], 3); the callee's reads_range is exhaled from half the holder's write / 2 share and given back (the callee's ensures)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  return ends(K, 4);
}

int tail(void)
    CERASTES_ENSURES(r, r == 6)
{
  return ends(&K[1], 3);
}

int main(void)
{
  int a = whole();
  int b = tail();
  CERASTES_CHECK(a == 5 && b == 6);
  (void)a;
  (void)b;
  return 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) (D-H3: a bare count is any integer expression that is not a product, a call, an effect or a `volatile` read): `malloc(n + 1)` and `calloc(n + 1, 1)` give blocks of `n + 1` slots, so the slot at index `n` is the last: it is written and read back (the `malloc` block) and read as 0 (the `calloc` block)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int with_nul(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(n + 1);
  if (p == NULL) {
    return -1;
  }
  p[n] = 3;
  int v = p[n];
  free(p);
  return v;
}

int with_nul_zeroed(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n + 1, 1);
  if (p == NULL) {
    return -1;
  }
  int v = p[n];
  CERASTES_CHECK(v == 0);
  free(p);
  return v;
}

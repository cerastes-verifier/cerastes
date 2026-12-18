// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (a): a character type reached through a typedef: `uint8_t *` is an `unsigned char` block, for `malloc(n * sizeof(uint8_t))`, the bare `malloc(n)` and `calloc(n, sizeof(uint8_t))`: the last slot is stored 200 and read back, and the zero-filled block reads 0 in its last slot
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>

int mul_u8(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 200)
{
  uint8_t *p = (uint8_t *)malloc(n * sizeof(uint8_t));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 200;
  int v = p[n - 1];
  free(p);
  return v;
}

int bare_u8(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 200)
{
  uint8_t *p = (uint8_t *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 200;
  int v = p[0];
  free(p);
  return v;
}

int zero_u8(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  uint8_t *p = (uint8_t *)calloc(n, sizeof(uint8_t));
  if (p == NULL) {
    return -1;
  }
  int v = p[n - 1];
  CERASTES_CHECK(v == 0);
  free(p);
  return v;
}

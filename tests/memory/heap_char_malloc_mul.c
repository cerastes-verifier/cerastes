// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) (the multiply spelling, 0065 item 16): `malloc(n * sizeof(T))` with `T` each character type (`char`, `signed char`, `unsigned char`) is a counted block of `n` slots, as for `int`; the product `n * 1UL` cannot overflow; the last slot is written, read and the block freed
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes (the three element types were refused before Part H: reject_malloc_count_char.c, heap_array_signed_char.c and heap_array_unsigned_char.c, retired)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int mul_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  char *p = (char *)malloc(n * sizeof(char));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

int mul_signed(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  signed char *p = (signed char *)malloc(n * sizeof(signed char));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

int mul_unsigned(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  unsigned char *p = (unsigned char *)malloc(n * sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

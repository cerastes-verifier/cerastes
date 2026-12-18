// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b), (c): `malloc(n)` for a character target is a counted block of `n` slots (a byte count is a count of characters): `char`, `signed char` and `unsigned char` each in their own function; the last slot is written and read back (`p[n - 1]`, the index the count makes the last) and `free(p)` consumes the whole block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the three functions in one unit (`char` and `signed char` are one VIR integer type, `unsigned char` another: two views are printed)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int bare_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

int bare_signed(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  signed char *p = (signed char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

int bare_unsigned(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  unsigned char *p = (unsigned char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[n - 1] = 9;
  int v = p[n - 1];
  free(p);
  return v;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b), (d): `calloc(n, 1)` for a character target is a counted block of `n` slots whose every cell holds the value 0 (the zero line rides the counted atom): the first and the last slot read as 0 with no write first, for each character type; the block is freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the time of three zero-line views in one unit (S61 (d)'s one-function shape took 3.7 s)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int zero_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int first = p[0];
  int last = p[n - 1];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}

int zero_signed(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  signed char *p = (signed char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int first = p[0];
  int last = p[n - 1];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}

int zero_unsigned(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  unsigned char *p = (unsigned char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int first = p[0];
  int last = p[n - 1];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) (D-H4): `calloc(n, sizeof(T))` for each character type and `calloc(n, sizeof *p)` read the same: the front end folds every element-size spelling to the constant 1 (`1UL`), so each is the counted `calloc` block with the zero line, and a read of the last slot is 0
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int zero_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, sizeof(char));
  if (p == NULL) {
    return -1;
  }
  int last = p[n - 1];
  CERASTES_CHECK(last == 0);
  free(p);
  return last;
}

int zero_signed(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  signed char *p = (signed char *)calloc(n, sizeof(signed char));
  if (p == NULL) {
    return -1;
  }
  int last = p[n - 1];
  CERASTES_CHECK(last == 0);
  free(p);
  return last;
}

int zero_unsigned(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  unsigned char *p = (unsigned char *)calloc(n, sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  int last = p[n - 1];
  CERASTES_CHECK(last == 0);
  free(p);
  return last;
}

int zero_by_object(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *q = (char *)calloc(n, sizeof *q);
  if (q == NULL) {
    return -1;
  }
  int last = q[n - 1];
  CERASTES_CHECK(last == 0);
  free(q);
  return last;
}

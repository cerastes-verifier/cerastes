// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b), (d): `calloc(16, 1)` is a counted block of 16 slots with the zero line: its first and last slots read 0 with no write first, and `calloc(16, sizeof(char))` reads the same; each block is freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int lit_calloc(void)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(16, 1);
  if (p == NULL) {
    return -1;
  }
  int first = p[0];
  int last = p[15];
  CERASTES_CHECK(first == 0 && last == 0);
  free(p);
  return first + last;
}

int lit_calloc_sizeof(void)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *q = (char *)calloc(16, sizeof(char));
  if (q == NULL) {
    return -1;
  }
  int last = q[15];
  CERASTES_CHECK(last == 0);
  free(q);
  return last;
}

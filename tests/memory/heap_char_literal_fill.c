// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) (literal counts, the owner's answer 648): `malloc(16)`, `malloc(16 * sizeof(signed char))`, `calloc(16, 1)`, `calloc(8, sizeof(unsigned char))` and `malloc(2)` for a character target are counted blocks of `K` slots (`K >= 2`, the view's count the constant): a fill loop over the 16 slots with the quantified invariant, the last slot of each other block written or read, and each block freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes (each of these spellings was refused as `a constant allocation size other than sizeof(T)` before the owner's answer 648); UNSURE: five counted allocations of constants in one unit (`malloc` and `calloc` are two views)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool is_seven_c(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 7;
}

int lit_malloc(void)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  char *p = (char *)malloc(16);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 16 && cerastes_forall(is_seven_c, p, i))
  CERASTES_DECREASES(16 - i)
  while (i < 16) {
    p[i] = 7;
    i++;
  }
  int v = p[15];
  free(p);
  return v;
}

int lit_mul(void)
    CERASTES_ENSURES(r, r == -1 || r == 9)
{
  signed char *p = (signed char *)malloc(16 * sizeof(signed char));
  if (p == NULL) {
    return -1;
  }
  p[15] = 9;
  int v = p[15];
  free(p);
  return v;
}

int lit_calloc(void)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(16, 1);
  if (p == NULL) {
    return -1;
  }
  int v = p[15];
  CERASTES_CHECK(v == 0);
  free(p);
  return v;
}

int lit_calloc_sizeof(void)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  unsigned char *p = (unsigned char *)calloc(8, sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  int v = p[7];
  CERASTES_CHECK(v == 0);
  free(p);
  return v;
}

int lit_small(void)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(2);
  if (p == NULL) {
    return -1;
  }
  p[1] = 3;
  int v = p[1];
  free(p);
  return v;
}

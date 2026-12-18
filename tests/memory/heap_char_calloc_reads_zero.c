// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (d): the zero line covers the whole range `[0, n)`: a loop reads every slot of a `calloc(n, 1)` block, each is 0 (the quantified invariant `cerastes_forall(is_zero_c, p, n)` holds at the loop's entry from the zero row alone), for `char` and `unsigned char`; the block is freed whole
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: (a) the quantified invariant established at entry from the zero row (the loop place carries the block's values), (b) the time (two quantified invariants)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool is_zero_c(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

CERASTES_PURE bool is_zero_u(int k, const unsigned char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int read_all_c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && cerastes_forall(is_zero_c, p, n))
  CERASTES_DECREASES(n - j)
  while (j < n) {
    CERASTES_CHECK(p[j] == 0);
    j++;
  }
  free(p);
  return 0;
}

int read_all_u(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  unsigned char *p = (unsigned char *)calloc(n, sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && cerastes_forall(is_zero_u, p, n))
  CERASTES_DECREASES(n - j)
  while (j < n) {
    CERASTES_CHECK(p[j] == 0);
    j++;
  }
  free(p);
  return 0;
}

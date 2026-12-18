// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) with 0065 item 19 (heap_array_fill_read.c for characters): a fill loop writes `p[i] = 7` for `i < n` with the invariant `cerastes_forall(is_seven_c, p, i)` over a `malloc(n)` block, the block is read back (`p[n - 1]` is 7 from the invariant) and freed whole; `unsigned char` in a second function
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: after the loop the cells' flags come from the loop place (the rule heap_array_fill_read.c's second loop needs): the read `p[n - 1]` after the loop
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool is_seven_c(int k, const char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 7;
}

CERASTES_PURE bool is_seven_u(int k, const unsigned char *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 7;
}

int fill_c(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_c, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 7;
    i++;
  }
  int v = p[n - 1];
  free(p);
  return v;
}

int fill_u(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  unsigned char *p = (unsigned char *)malloc(n * sizeof(unsigned char));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_seven_u, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 7;
    i++;
  }
  int v = p[n - 1];
  free(p);
  return v;
}

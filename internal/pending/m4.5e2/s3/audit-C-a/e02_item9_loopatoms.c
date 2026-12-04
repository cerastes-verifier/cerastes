// audit C-a item 9: atoms at an offset written in a loop invariant or a check
#include <cerastes.h>
int l01(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_range(p + 1, n - 1))     // L5
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}
int l02(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(p[1]))                   // L12
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}
int l03(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int i = 0; int *q = p;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*(q + 1)))               // L19
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return 0;
}

// audit C-a: the invariant of a do ... while (0) (asserted once like a check): the new forms there
#include <cerastes.h>
int once_order(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_INVARIANT(!(p < q))
  do { a[0] = 1; } while (0);
  CERASTES_CHECK(q <= p);   // L7 must fail
  return a[0] + b[0];
}
int once_add(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p;
  CERASTES_INVARIANT(q != p + (n + 1))    // L12 must fail: out-of-bounds
  do { q = p; } while (0);
  return 0;
}
int once_read(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p;
  CERASTES_INVARIANT(*(q + 1) == *(q + 1))    // L18: a read through q + 1 in a once-invariant: rejected or built like a check?
  do { q = p; } while (0);
  return 0;
}
int once_diff(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_INVARIANT(q - p != 77)     // L24 must fail: pointer-comparison
  do { a[0] = 1; } while (0);
  return a[0] + b[0];
}

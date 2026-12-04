// audit C-a item 3 (reverse): annotation positions take the STATEMENT meaning: everything here should VERIFY with no pointer-comparison row
#include <cerastes.h>

int nothing(int v) CERASTES_ENSURES(r, r == v) { return v; }

int in_loop_body(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_CHECK(!(p < q));
    CERASTES_CHECK(!(q <= p));
    i++;
  }
  return a[0] + b[0];
}
int after_call(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  int x = nothing(3);
  CERASTES_CHECK(!(p < q) && x == 3);
  return a[0] + b[0];
}
int nested_cond(int c) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(c > 0 ? !(p < q) : (c < -3 ? !(q < p) : !(p >= q)));
  CERASTES_CHECK(!(c > 0 ? p < q : q <= p));
  return a[0] + b[0];
}
int same_object(void) {
  int a[4] = {0, 0, 0, 0}; int *p = a; int *q = a + 2;
  CERASTES_CHECK(p < q && p <= q && q > p && q >= p && !(q < p) && !(q <= p));
  CERASTES_CHECK((p < q) == (q > p));
  return a[0];
}
int inv_stmt(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && !(p < q) && !(q <= p))
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  CERASTES_CHECK(!(p >= q));
  return a[0] + b[0];
}

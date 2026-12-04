// audit C-a item 3: inside a function WITH a contract that states orderings/differences; code comparisons of pointers the contract says nothing about must report
#include <cerastes.h>

int callee(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p < q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && !(q < p) == (r == 7))
{
  if (p < q) { return 1; }  // L8 pointer-comparison (requires gives no one-object)
  return 2;                 // postcondition also fails (r == 2, nothing known)
}

int ret_cmp(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && (r == 0 || r == 1))
{
  return p <= q;  // L16 pointer-comparison
}

int after_call(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  int r = ret_cmp(a, b);
  (void)r;
  return a < b;  // L23 pointer-comparison (c++: maybe tautological/other)
}

long diff_code(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p <= q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(!(p <= q));
  return q - p;  // L31 pointer-comparison + overflow
}

long diff_code_after_inv(int n) CERASTES_REQUIRES(0 <= n) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b; int i = 0; long d = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && !(p <= q))
  CERASTES_DECREASES(n - i)
  while (i < n) { d = q - p; i++; }  // L38 pointer-comparison + overflow
  return d;
}

int cmp_in_loop_cond_with_inv_stmt(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (p <= q || !(p <= q)))
  CERASTES_DECREASES(n - i)
  while (i < n && !(q < p)) { i++; }  // L49 pointer-comparison
  return i;
}

// audit C-a item 2: an ordering as the guard of an atom, used by the body
#include <cerastes.h>
void wr3(int *p, int *q)                                             // verifies
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p <= q || q < p) && (p < q ? cerastes_owns(*p) : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && (p < q ? cerastes_owns(*p) : 1))
{
  if (p < q) { *p = 1; }
}
void wr4(int *p, int *q)                                             // the guard is the negation: a caller with two objects DOES pass the permission
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (!(p < q) ? cerastes_owns(*p) : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q) && (!(p < q) ? cerastes_owns(*p) : 1));
int caller(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0};
  a[0] = 5;
  wr3(a, b);                 // L16 must fail: precondition (p <= q || q < p)
  return a[0];
}
int caller4(void) {
  int a[1] = {5}; int b[2] = {0, 0};
  wr4(a, b);                 // two objects: !(p < q) holds: the callee owned a[0] and may have written it
  CERASTES_CHECK(a[0] == 5); // L22 must fail
  return a[0];
}
int caller5(void) {
  int a[2] = {5, 6};
  wr4(a, a + 1);             // one object, a < a + 1: the guard is false: nothing passed
  CERASTES_CHECK(a[0] == 5); // verifies
  return a[0];
}
int *res_order(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{ (void)n; return p; }
int *res_order_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{ (void)n; return p + n; }   // L39 must fail: postcondition
int *res_null_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && !(r < p) && !(p + n <= r))
{ (void)n; (void)p; return 0; }   // verifies: the negations admit null. A caller must not conclude r is in the range:
int use_res(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *r = res_null_wrong(p, n);
  return *r;                 // L49 must fail: null-dereference / permission
}

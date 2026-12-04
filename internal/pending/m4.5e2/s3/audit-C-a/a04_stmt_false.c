// audit C-a item 2: nothing false may verify through the statement meaning. Every marked line must FAIL (check) or the function's contract must fail
#include <cerastes.h>
#include <stddef.h>

int neg_check(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(!(p < q));
  CERASTES_CHECK(q <= p);  // L7 must fail (check)
  return a[0] + b[0];
}
int eq_mix(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK((p <= q) == !(q < p));  // L12 must fail: false == true
  return a[0] + b[0];
}
int total(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(p < q || p == q || q < p);  // L17 must fail (no trichotomy over two objects)
  return a[0] + b[0];
}
void req_neg(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(p < q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(q <= p);  // L24 must fail
}
void req_cond(int *p, int *q, int c)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (c ? p < q : !(p < q)))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(p < q || q <= p);  // L30 must fail
}
void req_impl(int *p, int *q, int c)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (!(p <= q) || c == 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(c == 1 || q < p);  // L36 must fail
}
int ens_body(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && (p <= q || q <= p))
{
  return 0;  // L42 postcondition must fail (nothing says one object)
}
int ens_neg_body(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p != q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && !(p <= q) && !(q <= p))
{
  return 0;  // L48 postcondition must fail (they may be in one object)
}
void null_var(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  int *q = NULL;
  int *z = q;
  CERASTES_CHECK(!(p <= q) && !(q <= p) && !(q <= z));  // verifies: null is in no object
  CERASTES_CHECK(z <= q);  // L58 must fail
}
void self_var(int *p, int *r)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(r) && p == r)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(r))
{
  CERASTES_CHECK(p <= r);  // L62 must fail: p may be null
}

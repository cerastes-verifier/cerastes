// audit C-a item 5: the pointer difference in an annotation. Marked lines must fail
#include <cerastes.h>
#include <stddef.h>

void req_no_order(int *p, int *q)                 // L5 must fail: pointer-comparison (+ overflow)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && q - p == 1)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }

void req_order(int *p, int *q)                    // verifies
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == 1)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  CERASTES_CHECK(p < q);
}
void req_neg_order(int *p, int *q)                // L16 must fail: !(q < p) does not give one object
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && !(q < p) && q - p >= 0)
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }

long ens_diff_bodiless(int *p, int *q)            // L21 must fail: the ensures' own row
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p);

long ens_diff_body(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p)
{
  return q - p;   // verifies
}
long ens_diff_wrong(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == q - p)
{
  return p - q;   // L34 must fail (postcondition) unless p == q
}
void null_operand(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p))
{
  int *z = NULL;
  CERASTES_CHECK(z - z == 0);   // L41 must fail: pointer-comparison (null operands)
  CERASTES_CHECK(p - z != 7);   // L42 must fail
}
void two_objects_check(void) {
  int a[2] = {0, 0}; int b[2] = {0, 0}; int *p = a; int *q = b;
  CERASTES_CHECK(q - p != 12345);  // L46 must fail: pointer-comparison
  (void)p; (void)q;
}
void cond_guard(int *p, int *q)                   // verifies: the row is under the ?: guard
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p <= q ? q - p <= 4 : 1))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{ (void)p; (void)q; }
void caller_of_req_order(void) {
  int a[3] = {0, 0, 0}; int b[2] = {0, 0};
  req_order(a, a + 1);    // ok
  req_order(a, b);        // L56 must fail: precondition
  req_order(a + 1, a);    // L57 must fail
}

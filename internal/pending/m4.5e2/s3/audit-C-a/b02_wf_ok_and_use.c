// audit C-a item 4: what verifies, and what a body or a caller may NOT conclude. Marked lines must fail; unmarked functions verify
#include <cerastes.h>

int body_uses(int *p, int *q, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n && q == p + i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(q != p);  // L8 must fail (i may be 0)
  return 0;
}
int body_writes_past(int *p, int *q, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n && q == p + i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  *q = 1;  // L15 must fail (i may be n: one past the end)
  return 0;
}
int body_writes_in(int *p, int *q, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n && q == p + i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[i] == 1)
{
  *q = 1;  // verifies
  return 0;
}
int sub_ok(int *p, int *q, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n && q == p + i)
    CERASTES_REQUIRES(q - p == i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return 0;  // does the difference's one-object row follow from q == p + i? (either answer is sound; record it)
}
int unsigned_ok(int *p, int *q, int n, unsigned u)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && u <= (unsigned)n && q == p + u)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(q == p + u);
  return 0;
}
void callee_q(int *p, int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && q == p + 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[1] == 9)
{
  q[-1] = 9;
}
int caller_derived(void) {
  int a[5] = {0, 0, 0, 0, 0};
  callee_q(&a[1], 4, &a[3]);    // ok
  callee_q(a + 1, 4, a + 3);    // ok
  CERASTES_CHECK(a[2] == 9);
  return a[2];
}
int caller_wrong_q(void) {
  int a[5] = {0, 0, 0, 0, 0};
  callee_q(&a[1], 4, &a[4]);    // L52 must fail: precondition (q == p + 2)
  return a[2];
}
int caller_short(int k)
    CERASTES_REQUIRES(0 <= k && k <= 3)
{
  int a[5] = {0, 0, 0, 0, 0};
  callee_q(a + k, 3, a + k + 2);  // L59 must fail: k may be 3: the range a[3..6) is not held (and a + 5 is fine)
  return a[2];
}
int *ens_checked(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  p = p + i;       // the parameter is assigned: the ensures' p is the entry value
  return p;        // verifies
}
int *ens_assigned_wrong(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  p = p + 1;
  return p + i;    // L74 must fail: entry p + i + 1
}

// audit C-a item 4: an invariant's obligation lines (entry and back edge) and a check's rows. Marked lines must fail
#include <cerastes.h>
#include <stddef.h>

int entry_row(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = n + 5; int *q = p; int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && (q == p + i || k >= 0))  // L9 must fail on entry: p + i out of bounds, the || does not guard the left operand
  CERASTES_DECREASES(n - k)
  while (k < n) { k++; }
  return 0;
}
int back_edge_row(int *p, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0; int *q = p;
  CERASTES_INVARIANT(0 <= i && i <= m && (q == p + i || i >= 0))  // L19 must fail at the back edge: i grows to m > n
  CERASTES_DECREASES(m - i)
  while (i < m) { i++; }
  return 0;
}
int after_loop_no_fact(int *p, int n, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && (i > n || p + i != p + n || i >= 0))
  CERASTES_DECREASES(m - i)
  while (i < m) { i++; }
  CERASTES_CHECK(m <= n);  // L32 must fail: nothing bounds m by n
  return 0;
}
int check_rows(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *q = p;
  CERASTES_CHECK(q != p + (n + 1));  // L40 must fail: out-of-bounds row of the check (the value itself would be true)
  return 0;
}
int check_null(int *p, int *q)
{
  CERASTES_CHECK(p + 0 == p);  // L45 must fail: null-dereference (p may be null) and lifetime
  (void)q;
  return 0;
}
int check_sub(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  CERASTES_CHECK(p - 1 != p);  // L53 must fail: before the start
  return 0;
}
int inv_diff(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int b[2] = {0, 0}; int *q = b; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q - p == 0 || i >= 0))  // L61 must fail: the difference's one-object row (entry)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
  return b[0];
}
int inv_diff_ok(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i && q - p == i && p <= q)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; q++; }
  return (int)(q - p);  // verifies
}

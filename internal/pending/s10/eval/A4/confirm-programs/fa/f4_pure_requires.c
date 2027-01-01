#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
CERASTES_PURE bool same_at(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}
// its requires is a quantifier
CERASTES_PURE int at(const int *a, int n, int k)
    CERASTES_REQUIRES(0 <= k && k < n && cerastes_reads_range(a, n) && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[k];
}
CERASTES_PURE bool equal(const int *a, const int *b, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(same_at, a, b, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(same_at, a, b, n))
    CERASTES_DECREASES(n)
{
  return n == 0 || (a[n - 1] == b[n - 1] && equal(a, b, n - 1));
}
// applied where the quantifier is not known
void check_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(at(a, 4, 2) >= 0);
}
void check_ok(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(at(a, 4, 2) >= 0);
}
// in a contract, where the quantifier covers less
int contract_bad(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, 3) && at(a, 4, 3) >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && r >= 0)
{
  return a[3];
}
// behind a write
void stale_bad(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_owns_range(a, 4))
{
  a[1] = -1;
  CERASTES_CHECK(at(a, 4, 2) >= 0);
}
// a false result says that some element differs, not this one
void differ_bad(const int *a, const int *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && !equal(a, b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  CERASTES_CHECK(a[0] != b[0]);
}
void differ_ok(const int *a, const int *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && equal(a, b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  CERASTES_CHECK(a[0] == b[0]);
}
// equal arrays, and then one is written
void equal_bad(int *a, const int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && cerastes_reads_range(b, 2) && equal(a, b, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && cerastes_reads_range(b, 2) && equal(a, b, 2))
{
  a[1] = b[0];
}
int main(void)
{
  return 0;
}

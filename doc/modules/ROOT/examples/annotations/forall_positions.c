// expect: verified
// expect: native-ok
// mode: c23, c++20
// A search says with || what it knows while it has found nothing.
// tag::search[]
#include <cerastes.h>

CERASTES_PURE bool differs(int i, const int *a, int n, int x)
{
  return !(0 <= i && i < n) || a[i] != x;
}

bool contains(const int *a, int n, int x)
    CERASTES_REQUIRES(n >= 0 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && (r || cerastes_forall(differs, a, n, x)))
{
  bool found = false;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (found || cerastes_forall(differs, a, i, x)))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (a[i] == x) {
      found = true;
    }
    i = i + 1;
  }
  return found;
}
// end::search[]

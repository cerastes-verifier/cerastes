// expect: error invariant-preserved @ L28
// mode: c23, c++20
// The loop also clears the value, so the invariant that says the values are kept is not preserved.
// Derived from arrays_items_clear.c.
// tag::source[]
#include <cerastes.h>

struct item {
  int count;
  int value;
};

CERASTES_PURE bool count_zero(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || p[i].count == 0;
}

CERASTES_PURE bool value_kept(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || p[i].value == cerastes_old(p[i].value);
}

void clear_counts(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(count_zero, p, n) && cerastes_forall(value_kept, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(count_zero, p, i) && cerastes_forall(value_kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].count = 0;
    p[i].value = 0;  // BUG: the value is not kept
    i = i + 1;
  }
}
// end::source[]

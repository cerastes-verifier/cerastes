// expect: error postcondition @ L23
// mode: c23, c++20
// `release` writes a negative value into item `k` and leaves `used` as it was, so the quantified `ensures` fails.
#include <cerastes.h>

struct item {
  bool used;
  int value;
};

CERASTES_PURE bool item_ok(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || !p[i].used || p[i].value >= 0;
}

// tag::bad[]
void release(struct item *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k < n && cerastes_forall(item_ok, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(item_ok, p, n))
{
  (void)n;
  p[k].value = -1;
}
// end::bad[]

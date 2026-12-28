// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

struct item {
  bool used;
  int value;
};

CERASTES_PURE bool item_ok(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || !p[i].used || p[i].value >= 0;
}

CERASTES_PURE bool item_free(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || !p[i].used;
}

void clear(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(item_free, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(item_free, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].used = false;
    i = i + 1;
  }
}
// end::source[]

// tag::check[]
int second_value(void)
    CERASTES_ENSURES(r, r >= 0)
{
  struct item t[2];
  t[0].used = false;
  t[0].value = 0;
  t[1].used = true;
  t[1].value = 4;
  CERASTES_CHECK(cerastes_forall(item_ok, t, 2));
  return t[1].value;
}
// end::check[]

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

int value_at(const struct item *p, int n, int k)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= k && k < n && cerastes_forall(item_ok, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  if (p[k].used) {
    return p[k].value;
  }
  return 0;
}

void release(struct item *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k < n && cerastes_forall(item_ok, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(item_ok, p, n))
{
  (void)n;
  p[k].used = false;
}
// end::source[]

// tag::old[]
CERASTES_PURE bool others_kept(int i, const struct item *p, int n, int k)
{
  return !(0 <= i && i < n && i != k) || (p[i].value == cerastes_old(p[i].value) && p[i].used == cerastes_old(p[i].used));
}

CERASTES_PURE bool used_kept(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || p[i].used == cerastes_old(p[i].used);
}

void set_value(struct item *p, int n, int k, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[k].value == v && cerastes_forall(others_kept, p, n, k) && cerastes_forall(used_kept, p, n))
{
  (void)n;
  p[k].value = v;
}
// end::old[]

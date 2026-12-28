// expect: error invariant-preserved @ L21
// mode: c23, c++20
#include <cerastes.h>

struct item {
  bool used;
  int value;
};

CERASTES_PURE bool item_free(int i, const struct item *p, int n)
{
  return !(0 <= i && i < n) || !p[i].used;
}

// tag::bad[]
void clear(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(item_free, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(item_free, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].value = 0;
    i = i + 1;
  }
}
// end::bad[]

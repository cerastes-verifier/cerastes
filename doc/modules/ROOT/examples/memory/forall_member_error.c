// expect: error invariant-preserved @ L22
// mode: c23, c++20
#include <cerastes.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool zero_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == 0;
}

// tag::bad[]
void clear(struct table *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && t->len == 0 && cerastes_forall(zero_at, t->val, 4))
{
  int i = 0;
  t->len = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && t->len == 0 && cerastes_forall(zero_at, t->val, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    t->val[i] = 1;
    i = i + 1;
  }
}
// end::bad[]

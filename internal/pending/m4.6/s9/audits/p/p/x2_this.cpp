#include <cerastes.h>

struct S {
  char c;
  bool same(const S *o) const
      CERASTES_ENSURES(r, r == (this == o));
};

int f()
    CERASTES_ENSURES(r, r == 0)
{
  S x[1] = {{0}};
  S y[1] = {{0}};
  bool s = y[0].same(&x[1]);
  if (s) {
    return 1;
  }
  return 0;
}

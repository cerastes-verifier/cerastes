#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  static struct two s;
  static int g;
  if (k == 1) {
    s.a = 5;
    return &s.a;
  }
  g = 5;
  s.b = 7;
  return &g;
}

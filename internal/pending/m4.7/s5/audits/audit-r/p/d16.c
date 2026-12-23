#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }

int main(void)
{
  any_fn *m2[2][2] = {{zero, zero}, {zero, zero}};
  pos_fn *t1[2] = {one, one};
  t1[0] = m2[1][0];
  t1[1] = *m2[0];
  int r = t1[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
typedef any_fn *tab2_t[2];
int main(void)
{
  tab2_t t2 = {zero, zero};
  pos_fn **p = t2;
  int r = p[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct tb2 { any_fn *t[1]; };
static struct tb2 mk(void) { struct tb2 b; b.t[0] = zero; return b; }
int main(void)
{
  pos_fn *t1[1] = {one};
  t1[0] = mk().t[0];
  int r = t1[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

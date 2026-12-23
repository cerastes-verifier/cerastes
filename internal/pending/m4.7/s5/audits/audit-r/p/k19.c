#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct e2 { any_fn *cb; };
int main(void)
{
  struct e2 a[1];
  a[0].cb = zero;
  pos_fn **p = &a[0].cb;
  int r = p[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

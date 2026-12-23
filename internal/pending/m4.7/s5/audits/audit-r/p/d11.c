#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct tb1 { pos_fn *t[1]; };
struct tb2 { any_fn *t[1]; };
int main(void)
{
  struct tb2 b = {{zero}};
  struct tb1 a;
  a.t[0] = one;
  struct tb1 *pa = &a;
  struct tb2 *pb = &b;
  pa->t[0] = pb->t[0];
  int r = a.t[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

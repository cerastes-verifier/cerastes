#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct tb { any_fn *t[1]; pos_fn *u[1]; };
int main(void)
{
  tb o{.t = {zero}, .u = {zero}};
  int r = o.u[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

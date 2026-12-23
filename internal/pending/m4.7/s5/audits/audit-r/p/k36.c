#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static any_fn *const ct2[1] = {zero};
struct tb { pos_fn *t[1]; };
int main(void)
{
  struct tb o = {{ct2[0]}};
  int r = o.t[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

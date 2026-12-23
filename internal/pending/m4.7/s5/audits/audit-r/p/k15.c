#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
any_fn *gt[1] = {zero};
int main(void)
{
  extern pos_fn *gt[1];
  int r = gt[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}

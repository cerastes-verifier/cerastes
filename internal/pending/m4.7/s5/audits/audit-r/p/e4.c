#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
typedef int (*unop)(int);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static pos_fn *pick1(int k) CERASTES_ENSURES(r, r != NULL) { (void)k; return one; }
int main(void)
{
  typeof(pick1(1)) p = zero;
  int r = p(1);
  CERASTES_CHECK(r > 0);
  return r;
}

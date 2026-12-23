#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static pos_fn *pick(void) CERASTES_ENSURES(r, r != NULL);
static any_fn *pick(void) CERASTES_ENSURES(r, r != NULL) { return zero; }
int main(void)
{
  pos_fn *p = pick();
  int r = p(1);
  CERASTES_CHECK(r > 0);
  return r;
}

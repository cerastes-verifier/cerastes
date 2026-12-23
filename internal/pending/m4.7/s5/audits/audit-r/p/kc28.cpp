#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static auto pick(int k) -> pos_fn * { return k > 0 ? one : zero; }
int main(void)
{
  pos_fn *p = pick(1);
  if (p == nullptr) { return 0; }
  int r = p(1);
  CERASTES_CHECK(r > 0);
  return r;
}

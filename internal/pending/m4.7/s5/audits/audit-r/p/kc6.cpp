#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }

int main(void)
{
  any_fn *t2[2] = {zero, zero};
  int r = 0;
  for (auto q : t2) { pos_fn *p = q; r = p(1); }
  CERASTES_CHECK(r > 0);
  return r;
}

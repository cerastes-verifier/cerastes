#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }

int main(void)
{
  pos_fn *t1[2] = {one, one};
  decltype(t1) t2 = {zero, zero};
  int r = t2[0](1);
  return r;
}

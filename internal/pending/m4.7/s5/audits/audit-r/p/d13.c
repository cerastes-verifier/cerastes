#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static int call3(pos_fn *t[static 2]) CERASTES_REQUIRES(t[0] != NULL) CERASTES_ENSURES(r, r > 0) { return t[0](1); }
int main(void)
{
  any_fn *t2[2] = {zero, zero};
  return call3(t2);
}

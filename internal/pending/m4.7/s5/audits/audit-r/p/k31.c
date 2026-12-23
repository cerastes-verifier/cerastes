#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static any_fn *const ct2[1] = {zero};
static int callp(pos_fn *p) CERASTES_REQUIRES(p != NULL) CERASTES_ENSURES(r, r > 0) { return p(1); }
int main(void)
{
  return callp(ct2[0]);
}

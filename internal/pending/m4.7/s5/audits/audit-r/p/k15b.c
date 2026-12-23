#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
extern pos_fn *gt[];
static int use(void) CERASTES_REQUIRES(cerastes_reads_range(gt, 1) && gt[0] != NULL) { int r = gt[0](1); CERASTES_CHECK(r > 0); return r; }
any_fn *gt[1] = {zero};
int main(void)
{
  return 0;
}

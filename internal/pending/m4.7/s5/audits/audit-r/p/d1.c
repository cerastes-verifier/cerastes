#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static any_fn *gt2[1] = {zero};
static pos_fn **get(void) CERASTES_REQUIRES(true) { return gt2; }
int main(void)
{
  pos_fn **p = get();
  return p != NULL;
}

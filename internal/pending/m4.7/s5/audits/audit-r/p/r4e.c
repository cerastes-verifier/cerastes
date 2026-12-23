#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
typedef int inc_fn(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1);
static inc_fn *gt[1] = {inc};
static int clear(void) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(r, cerastes_owns(gt) && r == 0 && gt[0] == NULL)
{
  gt[0] = NULL;
  return 0;
}
int main(void)
{
  int r = gt[0](clear()); // null if clear() runs first
  return r;
}

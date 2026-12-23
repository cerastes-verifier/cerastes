#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
typedef int inc_fn(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1);
static int g = 0;
static int setg(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && r == 0 && g == 1)
{
  g = 1;
  return 0;
}
int main(void)
{
  inc_fn *t[2] = {inc, NULL};
  int r = t[g](setg()); // t[0] or t[1]: C leaves the order open
  return r;
}

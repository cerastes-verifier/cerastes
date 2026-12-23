#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
typedef int inc_fn(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1);
static int g = 0;
static inc_fn *pick(int k) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && r == inc && g == 5)
{
  (void)k;
  g = 5;
  return inc;
}
int main(void)
{
  int r = pick(1)(g);
  CERASTES_CHECK(r == 6); // C leaves the order open: g may be read first
  return r;
}

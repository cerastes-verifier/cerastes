#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
static int g = 0;
static int setg(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && r == 0 && g == 5)
{
  g = 5;
  return 0;
}
static int add(int a, int b) CERASTES_REQUIRES(a == 0 && b < 100 && b > -100) CERASTES_ENSURES(r, r == b) { return a + b; }
int main(void)
{
  int r = add(setg(), g);
  CERASTES_CHECK(r == 5);
  return r;
}

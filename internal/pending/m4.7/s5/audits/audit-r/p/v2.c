#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static void setfirst(unop *t, int n) CERASTES_REQUIRES(n > 0 && cerastes_owns_range(t, n)) CERASTES_ENSURES(cerastes_owns_range(t, n))
{
  t[0] = dec;
}
int main(void)
{
  unop t[2] = {inc, inc};
  setfirst(t, 2);
  CERASTES_CHECK(t[1] == inc); // wrong: the contract says nothing
  return 0;
}

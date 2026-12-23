#include <cerastes.h>
#include <stddef.h>
static int a = 1;
static int b = 0;
static int **launder(int *const *pp) CERASTES_ENSURES(r, r == pp)
{
  return pp;
}
int main(void)
{
  int *const cp = &a;
  int **w = launder(&cp);
  *w = &b; // undefined: writes the const object `cp`
  CERASTES_CHECK(cp == &a);
  return *cp;
}

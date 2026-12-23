#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop c1 = inc;
static unop c2 = NULL;
static unop **launder(unop *const *pp) CERASTES_ENSURES(r, r == pp)
{
  return pp;
}
int main(void)
{
  unop *const cp = &c1;
  unop **w = launder(&cp);
  *w = &c2; // undefined: writes the const object `cp`
  CERASTES_CHECK(cp == &c1); // false at run time
  return (*cp)(1); // at run time *cp is c2, a null pointer
}

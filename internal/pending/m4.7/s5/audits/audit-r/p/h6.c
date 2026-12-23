#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
unop *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns_range(r, 2))
{
  static unop tab[2];
  return tab;
}
unop *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int main(void)
{
  unop *p = where();
  p[1] = inc;
  unop *c = cell();
  *c = NULL;
  CERASTES_CHECK(p[1] == inc);
  return 0;
}

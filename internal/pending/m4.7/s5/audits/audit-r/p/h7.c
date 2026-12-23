#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ops { unop tab[2]; };
unop *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ops o;
  return &o.tab[1];
}
unop *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int main(void)
{
  unop *p = where();
  *p = inc;
  unop *c = cell();
  *c = NULL;
  CERASTES_CHECK(*p == inc);
  return 0;
}

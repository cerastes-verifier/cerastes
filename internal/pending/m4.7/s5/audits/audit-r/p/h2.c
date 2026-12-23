#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ops { unop tab[2]; };
struct ops *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct ops o;
  return &o;
}
typedef int (*binop)(int, int);
binop *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int main(void)
{
  struct ops *p = where();
  p->tab[1] = inc;
  binop *c = cell();
  *c = NULL;
  CERASTES_CHECK(p->tab[1] == inc); // wrong if cell() gave &where()->tab[1] under the other type
  return 0;
}

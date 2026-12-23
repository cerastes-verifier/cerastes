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
unop **cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));
int main(void)
{
  struct ops *p = where();
  p->tab[1] = inc;
  unop **c = cell();
  **c = NULL;
  CERASTES_CHECK(p->tab[1] == inc); // wrong if *cell() is &where()->tab[1]
  return 0;
}

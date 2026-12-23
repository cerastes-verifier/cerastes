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
typedef void (*hook)(void);
hook *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int main(void)
{
  struct ops *p = where();
  p->tab[1] = inc;
  hook *c = cell();
  *c = NULL;
  CERASTES_CHECK(p->tab[1] == inc); // two function types with other results: C does not call them compatible
  return 0;
}

#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct ent { int k; unop cb; };
struct reg { struct ent e[2]; };
struct reg *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct reg o;
  return &o;
}
struct ent *cell(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int main(void)
{
  struct reg *p = where();
  p->e[1].cb = inc;
  struct ent *c = cell();
  c->cb = NULL;
  CERASTES_CHECK(p->e[1].cb == inc); // wrong if cell() gave &where()->e[1]
  return 0;
}

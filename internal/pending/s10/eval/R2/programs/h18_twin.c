// H18 twin: the same null pointer through a local: `null-dereference` expected at the formed address
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
static struct S gs = {1, 2};
int f(int c)
    CERASTES_ENSURES(r, r == 0)
{
  struct S *p = c ? &gs : (struct S *)NULL;
  int *q = &p->y;
  return 0;
}
int main(void)
{
  return f(0);
}

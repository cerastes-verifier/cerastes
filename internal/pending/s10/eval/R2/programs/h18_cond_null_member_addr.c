// H18: `&(c ? &s : NULL)->y` with c == 0: the address of a member of a null pointer is formed and not used
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
static struct S gs = {1, 2};
int f(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int *q = &(c ? &gs : (struct S *)NULL)->y;
  return 0;
}
int main(void)
{
  return f(0);
}

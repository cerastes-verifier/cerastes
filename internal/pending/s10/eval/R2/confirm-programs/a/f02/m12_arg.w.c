#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct In { int a; int b; };
struct S { int x; int y; int a[3]; struct In in; };
static struct S gs = {1, 2, {3, 4, 5}, {6, 7}};
int nn(const int *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int main(void)
{
  int c = 0;
  int r = nn(&(c ? &gs : NULL)->x);
  return r - 1;
}

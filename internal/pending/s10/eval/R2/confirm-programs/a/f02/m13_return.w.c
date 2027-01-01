#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct In { int a; int b; };
struct S { int x; int y; int a[3]; struct In in; };
static struct S gs = {1, 2, {3, 4, 5}, {6, 7}};
const int *fx(int c)
    CERASTES_ENSURES(r, r != NULL)
{
  return &(c ? &gs : NULL)->x;
}
int main(void)
{
  int c = 0;
  const int *q = fx(c);
  return 0;
}

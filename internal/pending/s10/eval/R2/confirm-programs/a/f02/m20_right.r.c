#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct In { int a; int b; };
struct S { int x; int y; int a[3]; struct In in; };
static struct S gs = {1, 2, {3, 4, 5}, {6, 7}};
int main(void)
{
  int c = 1;
  int *q = &(c ? &gs : (c == 2 ? &gs : (struct S *)NULL))->y;
  int *k = (c ? &gs : NULL)->a;
  int r = (&(c ? &gs : NULL)->x != NULL);
  CERASTES_CHECK(r == 1);
  return r - 1;
}

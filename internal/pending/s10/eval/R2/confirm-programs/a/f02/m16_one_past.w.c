#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct In { int a; int b; };
struct S { int x; int y; int a[3]; struct In in; };
static struct S gs = {1, 2, {3, 4, 5}, {6, 7}};
int main(void)
{
  int c = 0;
  struct S v[2] = {{1, 2, {3, 4, 5}, {6, 7}}, {1, 2, {3, 4, 5}, {6, 7}}};
  int *q = &(c == 0 ? &v[2] : &v[0])->y;
  return 0;
}

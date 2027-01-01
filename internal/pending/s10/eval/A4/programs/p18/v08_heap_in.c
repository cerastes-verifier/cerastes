#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct S a;
  a.x = 1;
  struct S *q = (struct S *)malloc(sizeof(struct S));
  if (q == NULL) {
    return 0;
  }
  *q = a;
  int r = q->y;
  free(q);
  return r;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

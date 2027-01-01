#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct S *p = (struct S *)malloc(sizeof(struct S));
  if (p == NULL) {
    return 0;
  }
  p->x = 1;
  struct S b = *p;
  free(p);
  return b.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

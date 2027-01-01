#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct A *p = (struct A *)malloc(sizeof(struct A));
  if (p == NULL) {
    return 0;
  }
  p->a[0] = 0;
  p->n = 0;
  struct A t = *p;
  free(p);
  return t.a[1];
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

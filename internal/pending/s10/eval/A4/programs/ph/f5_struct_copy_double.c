#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

struct H { int *p; int k; };
int main(void)
{
  struct H a;
  a.k = 0;
  a.p = (int *)malloc(sizeof(int));
  if (a.p == NULL) {
    return 0;
  }
  struct H b = a;
  free(a.p);
  free(b.p);
  return 0;
}

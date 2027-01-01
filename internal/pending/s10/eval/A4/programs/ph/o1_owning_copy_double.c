#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct buf a;
  a.n = 0;
  a.data = (int *)malloc(sizeof(int));
  struct buf b = a;
  free(a.data);
  free(b.data);
  return 0;
}

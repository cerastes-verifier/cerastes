#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct buf v[2];
  v[0].n = 0;
  v[1].n = 0;
  v[1].data = NULL;
  v[0].data = (int *)malloc(sizeof(int));
  return 0;
}

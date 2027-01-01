#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct A v[2];
  v[0].n = 0;
  v[0].a[2] = 1;
  return v[0].n;
}

#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  int m[2][3] = {{0, 0, 0}, {0, 0, 0}};
  int j = 3;
  m[0][j] = 1;
  return m[1][0];
}

#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(int c)
{
  switch (c) {
    int a[2] = {0, 0};
  case 1:
    return a[1];
  default:
    break;
  }
  return 0;
}
int main(void)
{
  if (f(1) != 0) {
    return 1;
  }
  return 0;
}

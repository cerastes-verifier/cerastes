#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(int c)
{
  switch (c) {
    int x = 5;
  case 1:
    return x;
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

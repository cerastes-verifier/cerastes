#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(void)
{
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    int a[2];
    if (i == 0) {
      a[0] = 5;
      a[1] = 5;
    }
    r = a[1];
    i++;
  }
  return r - 5;
}
int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

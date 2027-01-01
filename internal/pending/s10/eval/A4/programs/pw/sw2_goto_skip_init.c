#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(int c)
{
  if (c) {
    goto L;
  }
  int x = 5;
L:
  return x;
}
int main(void)
{
  if (f(1) != 0) {
    return 1;
  }
  return 0;
}

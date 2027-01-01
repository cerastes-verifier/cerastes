#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct S arr[2];
  struct S dst[2];
  arr[0].x = 0;
  arr[0].y = 0;
  arr[1].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    dst[i] = arr[i];
    i++;
  }
  return dst[1].y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

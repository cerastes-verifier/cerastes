#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct S arr[2];
  arr[0].x = 1;
  arr[0].y = 2;
  struct S b = arr[1];
  return b.x;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

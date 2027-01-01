#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct S a;
  struct S b;
  a.x = 1;
  a.y = 0;
  b.x = 0;
  struct S t = a;
  a = b;
  b = t;
  return a.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

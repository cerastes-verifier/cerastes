#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

int f(void)
{
  struct O o;
  o.in.x = 1;
  o.z = 0;
  struct O p = o;
  return p.in.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

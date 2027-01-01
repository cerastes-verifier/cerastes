#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static int gety(struct S s)
{
  return s.y;
}
int f(void)
{
  struct S a;
  a.x = 1;
  return gety(a);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

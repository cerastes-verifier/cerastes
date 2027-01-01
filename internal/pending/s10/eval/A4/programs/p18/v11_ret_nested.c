#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static struct O mk(int c)
{
  struct O o;
  o.z = 0;
  if (c) {
    o.in.x = 0;
    o.in.y = 0;
  }
  return o;
}
int f(void)
{
  struct O b = mk(0);
  struct S s = b.in;
  return s.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static struct S mk(int c)
{
  struct S a;
  a.x = 0;
  if (c) {
    a.y = 0;
  }
  return a;
}
int f(void)
{
  return mk(0).y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

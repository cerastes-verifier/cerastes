#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static struct S mk(void)
{
  struct S a;
  a.x = 1;
  return a;
}
int f(void)
{
  struct S b = mk();
  return b.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

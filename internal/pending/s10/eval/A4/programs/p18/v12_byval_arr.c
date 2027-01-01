#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static int get1(struct A s)
{
  return s.a[1];
}
int f(void)
{
  struct A s;
  s.a[0] = 0;
  s.n = 0;
  return get1(s);
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct O { struct S in; int z; };
struct A { int a[2]; int n; };

static void get(struct S *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  struct S a;
  a.x = 0;
  *out = a;
}
int f(void)
{
  struct S b;
  b.x = 0;
  b.y = 0;
  get(&b);
  return b.y;
}

int main(void)
{
  if (f() != 0) {
    return 1;
  }
  return 0;
}

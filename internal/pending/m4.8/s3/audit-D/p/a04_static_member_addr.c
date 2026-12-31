#include <cerastes.h>
#include <stddef.h>
struct T { int n; int data[4]; };
static int *f(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct T s;
  return &s.data[1];
}
int g(void) CERASTES_ENSURES(r, r == 4)
{
  int *p = f();
  *p = 4;
  return *p;
}

#include <cerastes.h>
struct S { int a[2]; int y; };
struct S gs;
int *f(void)
{
  int *q = gs.a + 3;
  return q;
}

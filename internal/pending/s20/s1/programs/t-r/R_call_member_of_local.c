#include <cerastes.h>
#include <stddef.h>
struct S { int a[3]; int b[3]; };
void z(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 3))
    CERASTES_ENSURES(cerastes_owns_range(a, 3))
{
  a[0] = 9;
}
void f(void)
{
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z(s.a);
    i = i + 1;
  }
  CERASTES_CHECK(s.b[1] == 5);
}

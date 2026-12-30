#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
void f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  struct S t = {{9, 9, 9, 9}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s = t;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
}

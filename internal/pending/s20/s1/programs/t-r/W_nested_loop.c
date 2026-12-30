#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
void f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      s.a[2] = 7;
      j = j + 1;
    }
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
}

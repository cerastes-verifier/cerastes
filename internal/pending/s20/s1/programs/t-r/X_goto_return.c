#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
int f(int k)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    if (k == 1) {
      goto out;
    }
    if (k == 2) {
      return s.a[2];
    }
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
out:
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0;
}

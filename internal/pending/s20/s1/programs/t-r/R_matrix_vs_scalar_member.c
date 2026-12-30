#include <cerastes.h>
#include <stddef.h>
struct S { int n; int m[2][2]; };
void f(void)
{
  struct S s = {0};
  s.n = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.m[1][1] = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.n == 5);
}

#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
void f(void)
{
  struct S s = {1, 2};
  struct S t = {3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.x = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.x == 1 && s.y == 2 && t.y == 4);
}

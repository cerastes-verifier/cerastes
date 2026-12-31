#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
void setx(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->x = 9;
}
void f(void)
{
  struct S s = {1, 2};
  struct S t = {3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    setx(&s);
    i = i + 1;
  }
  CERASTES_CHECK(t.x == 3 && t.y == 4);
}

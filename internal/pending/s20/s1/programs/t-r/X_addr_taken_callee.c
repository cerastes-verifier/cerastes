#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int n; };
void init(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->a[2] == 3)
{
  s->a[2] = 3;
}
void f(void)
{
  struct S s = {{0, 0, 0, 0}, 5};
  init(&s);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
}

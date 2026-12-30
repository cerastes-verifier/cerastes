#include <cerastes.h>
#include <stddef.h>
struct S { int a[4]; int *p; };
void w(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(s->p) && cerastes_owns(*s->p))
    CERASTES_ENSURES(cerastes_owns(s->p) && cerastes_owns(*s->p))
{
  *s->p = 7;
}
void f(void)
{
  struct S s = {{1, 2, 3, 4}, NULL};
  struct S t = {{0}, NULL};
  s.p = &t.a[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    w(&s);
    i = i + 1;
  }
  CERASTES_CHECK(t.a[2] == 0);
}

#include <cerastes.h>
#include <stdlib.h>
struct two { int a; int b; };

int *make(CERASTES_OWNING int *p, CERASTES_OWNING int *p2, CERASTES_OWNING struct two *s)
    CERASTES_REQUIRES(p != NULL && p2 != NULL && s != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5);
void right(void)
{
  int c = 0;
  int d = 0;
  struct two v = {0, 0};
  int *q = make(&c, &d, &v);
  CERASTES_CHECK(*q == 5);
  if (q == &d) {
    CERASTES_CHECK(d == 5);
  }
}
void wrong(void)
{
  int c = 0;
  int d = 0;
  struct two v = {0, 0};
  int *q = make(&c, &d, &v);
  if (q == &d) {
    CERASTES_CHECK(v.b == 5);
  }
}

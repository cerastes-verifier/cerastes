#include <cerastes.h>
struct item { const int id; int count; };
void touch(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  p->count = 0;
}
int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 1)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    touch(c);
    i++;
  }
  return c->id;
}

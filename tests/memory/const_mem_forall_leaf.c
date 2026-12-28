// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a quantifier that reads the `const` member itself (`a[i].x` of `struct cid`), in a contract over two `owns` atoms, and at the call
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct cid {
  const int x;
  const int y;
};

CERASTES_PURE bool xpos(int i, const struct cid *a, int n) { return !(0 <= i && i < n) || a[i].x > 0; }

int f(struct cid *p, struct cid *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(xpos, p, 1))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(xpos, p, 1) && p->x == cerastes_old(p->x))
{
  CERASTES_CHECK(p != q);
  CERASTES_CHECK(p->x > 0);
  return p == q ? 1 : 0;
}

int g(void)
{
  struct cid s = {7, 1};
  struct cid t = {8, 1};
  int r = f(&s, &t);
  CERASTES_CHECK(s.x == 7);
  return r > 1 ? 1 : 0;
}

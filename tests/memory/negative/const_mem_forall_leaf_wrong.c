// expect: error postcondition @ L23
// expect: error permission @ L28
// expect: error check @ L37
// expect: error check @ L46
// mode: c23, c++20
// twin: tests/memory/const_mem_forall_leaf.c
// Pins: a clause over the `const` leaf of the other object is not proved, one object passed twice is refused, the value stands and `check(false)` behind the call fails
// Pre-registered at the join of S15's Part M with M4.5e3's session 4 from Audit J's programs and their run
#include <cerastes.h>
#include <stddef.h>

struct cid {
  const int x;
  const int y;
};

CERASTES_PURE bool xpos(int i, const struct cid *a, int n) { return !(0 <= i && i < n) || a[i].x > 0; }

void f(struct cid *p, struct cid *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(xpos, p, 1))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && cerastes_forall(xpos, q, 1))
{
}  // <- post

int g(void)
{
  struct cid s = {7, 1};
  f(&s, &s);  // <- twice
  return 0;
}

int g2(void)
{
  struct cid s = {7, 1};
  struct cid t = {8, 1};
  f(&s, &t);
  CERASTES_CHECK(s.x == 7);  // <- value
  return 0;
}

int g3(void)
{
  struct cid s = {7, 1};
  struct cid t = {8, 1};
  f(&s, &t);
  CERASTES_CHECK(false);  // <- vac
  return 0;
}

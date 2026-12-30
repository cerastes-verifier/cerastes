// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 10 (b): two calls whose exact sets form no chain: a clause row that reads a bound local waits for its binding (Audit C's B1)
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

struct S
{
  int n;
  int m[2];
};

static int h1(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int h2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

static int gs(struct S *w, int x)
    CERASTES_REQUIRES(cerastes_owns(*w) && w != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*w) && r == x)
{
  (void)w;
  return x;
}

int pass(int c)
{
  struct S v[2] = {};
  struct S u[2] = {};
  int r = gs(&v[c ? 1 : 0], h1()) + gs(&u[c ? 1 : 0], (h2(), 1));
  CERASTES_CHECK(r == 2);
  return r;
}

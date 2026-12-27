// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a structure initialized from a `const` one through a pointer to `const` and from a `const` by-value parameter, and a `const` structure initialized from a mutable one (the copy that adds `const`): the mutable copies are writable, and each copy holds its source's values at the time of the copy
// Pre-registered from record 0078 item 2 and the rulings on the copies (test-mutator-b report 1, edg-backend-c reports 1 and 2), before any run of this text
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static int through(const struct S *cp)
    CERASTES_REQUIRES(cerastes_reads(*cp))
    CERASTES_ENSURES(r, cerastes_reads(*cp) && r == cp->x)
{
  struct S m = *cp;
  m.y = 0;
  return m.x;
}

static int by_value(const struct S s)
    CERASTES_ENSURES(r, r == s.y)
{
  struct S m = s;
  m.x = 0;
  return m.y;
}

static int adds_const(void)
    CERASTES_ENSURES(r, r == 6)
{
  struct S n = {6, 1};
  const struct S m = n;
  n.x = 0;
  CERASTES_CHECK(m.x == 6 && m.y == 1);
  return m.x + n.x;
}

int use(void)
    CERASTES_ENSURES(r, r == 13)
{
  const struct S c = {4, 3};
  int a = through(&c);
  int b = by_value(c);
  return a + b + adds_const();
}

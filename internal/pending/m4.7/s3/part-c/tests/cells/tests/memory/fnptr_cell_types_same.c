// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 3: one type through a member, a local, a `K **` store and a load
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct slot {
  first_fn *f;
};

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

int use(void)
{
  struct slot s;
  s.f = zero;
  first_fn *p = s.f;
  first_fn **pp = &p;
  *pp = s.f;
  s.f = *pp;
  int r = s.f(1);
  CERASTES_CHECK(r >= 0);
  return r;
}

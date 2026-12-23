// expect: verified
// expect: native-ok
// mode: c23
// c-only: a C++ `auto` function-pointer local is refused (fnptr_reject_auto_cpp.cpp)
// Pins: record 0076 item 1: the contract is reached through C23's `auto`, `typeof(p)` and `typeof(T)`; each caller needs the type's `ensures`
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);

int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

int by_auto(limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  auto q = p;
  return q(1);
}

int by_typeof_value(limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  typeof(p) q = p;
  return q(2);
}

int by_typeof_type(typeof(limit_fn) *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(3);
}

int by_typeof_local(limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  typeof(limit_fn) *q = p;
  return q(4);
}

int use(void)
{
  return by_auto(one) + by_typeof_value(one) + by_typeof_type(one) + by_typeof_local(one);
}

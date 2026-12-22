// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1: the contract is reached through every spelling of the type: `T *p`, `T p`, `U *p` with `typedef T U`, `PT p` and `const PT p` with `typedef T *PT`, `__typeof__(p)`, `__typeof__(T) *`; each caller needs the type's `ensures`
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);

typedef limit_fn alias_fn;
typedef limit_fn *limit_ptr;

int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

int by_star(limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(1);
}

int by_plain(limit_fn p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(2);
}

int by_alias(alias_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(3);
}

int by_pointer_typedef(limit_ptr p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(4);
}

int by_const_pointer_typedef(const limit_ptr p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(5);
}

int by_typeof(limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  __typeof__(p) q = p;
  return q(6);
}

int by_typeof_type(__typeof__(limit_fn) *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(7);
}

int use(void)
{
  return by_star(one) + by_plain(one) + by_alias(one) + by_pointer_typedef(one) + by_const_pointer_typedef(one) + by_typeof(one) + by_typeof_type(one);
}

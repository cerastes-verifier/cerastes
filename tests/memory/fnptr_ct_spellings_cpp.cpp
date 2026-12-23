// expect: verified
// expect: native-ok
// Pins: record 0076 item 1: the contract is reached through C++ spellings: a typedef in a namespace (qualified, and through a using-declaration and a namespace alias), a typedef under `extern "C"`, `decltype(p)`; each caller needs the type's `ensures`
#include <cerastes.h>
#include <cstddef>

namespace outer
{
typedef int limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);
} // namespace outer

extern "C" {
typedef int c_limit_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 10);
}

namespace user
{
using outer::limit_fn;
} // namespace user

namespace shortcut = outer;

int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

int by_qualified(outer::limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(1);
}

int by_using(user::limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(2);
}

int by_namespace_alias(shortcut::limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(3);
}

int by_extern_c(c_limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  return p(4);
}

int by_decltype(outer::limit_fn *p)
    CERASTES_REQUIRES(p != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 10)
{
  decltype(p) q = p;
  return q(5);
}

int use()
{
  return by_qualified(one) + by_using(one) + by_namespace_alias(one) + by_extern_c(one) + by_decltype(one);
}

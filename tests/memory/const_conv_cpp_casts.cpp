// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 3: `const_cast` and `static_cast` that drop and add `const` at the pointee, in code and in a contract
// Pre-registered from record 0078 item 3 (Part C), before any run: verified (C++20)
#include <cerastes.h>
#include <stddef.h>

int *unconst(const int *v)
    CERASTES_REQUIRES(cerastes_live(v))
    CERASTES_ENSURES(r, cerastes_live(v) && r == const_cast<int *>(v) && static_cast<const int *>(r) == v)
{
  return const_cast<int *>(v);
}

int use()
    CERASTES_ENSURES(r, r == 2)
{
  int x = 1;
  int *p = unconst(&x);
  *p = 2;
  const int *cp = static_cast<const int *>(p);
  return *cp;
}

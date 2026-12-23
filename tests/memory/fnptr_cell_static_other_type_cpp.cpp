// expect: verified
// expect: native-ok
// Pins: record 0076 item 8 (C), question 743 (c): in C++ with `extern "C"` declarations, function types with other result types are two types
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef long wide_fn(int x);
typedef int unop(int x);

extern "C" wide_fn **lookup(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r))
{
  static int (*s)(int);
  return &s;
}

bool use(void)
{
  wide_fn **p = lookup();
  return *p != nullptr;
}

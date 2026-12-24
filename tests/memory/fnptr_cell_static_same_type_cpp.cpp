// expect: verified
// expect: native-ok
// Pins: record 0076 items 8 and 19: the same in C++ with an `extern "C"` declaration: an output of exactly the type of the handed-out function pointer; what the value is stays unknown, so it is tested
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef long wide_fn(int x);

extern "C" wide_fn **lookup(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));

wide_fn **where(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r))
{
  static long (*s)(int);
  return &s;
}

bool use(void)
{
  wide_fn **p = lookup();
  if (*p != nullptr)
  {
    CERASTES_CHECK(*p != nullptr);
  }
  return *p != nullptr;
}

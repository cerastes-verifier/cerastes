// expect: rejected cerastes-unsupported_declaration @ L10
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: `_ZL5counti` is the mangled name of the `static` function `count`, so the call with C linkage
// runs `count(1)`, which sets `n` to 8: the check of `n == 7` was verified, and a clang or gcc binary without optimization
// returns 1.  The written contract of `_ZL5counti` is true.  The declaration is refused.
#include <cerastes.h>

extern "C" int
// the name is reserved for the compiler
_ZL5counti(int again)  // <- here
    CERASTES_ENSURES(1 == 1);
static int count(int again)
{
  static int n = 0;
  if (again != 0) {
    n = 8;
    return 0;
  }
  n = 7;
  _ZL5counti(1);
  CERASTES_CHECK(n == 7);
  return n;
}

int main()
{
  return count(0) == 7 ? 0 : 1;
}

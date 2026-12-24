// expect: rejected cerastes-unsupported_declaration @ L11
// expect: frontend-warning declared_but_not_referenced @ L13
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: g++ does not mangle a `static` function of an `extern "C"` block, also where a typedef from
// outside the block gives it a type with C++ linkage: `6 / y` is 0 in a g++ binary without optimization, which returns 1,
// while the check of `z == 2` was verified.
#include <cerastes.h>

typedef __int128 Div(__int128, __int128);
extern "C" {
static Div __divti3;  // <- here
}
static __int128 __divti3(__int128 a, __int128 b)
{
  (void)a;
  (void)b;
  return 0;
}

int main()
{
  __int128 y = 3;
  __int128 z = 6 / y;
  CERASTES_CHECK(z == 2);
  return z == 2 ? 0 : 1;
}

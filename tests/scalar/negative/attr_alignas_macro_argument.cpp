// expect: rejected cerastes-unsupported_attribute @ L11
// expect: frontend-warning unattached_attribute @ L11
// mode: c++20
// twin: tests/scalar/attr_allowed_ok_cpp.cpp
// Pins: 0011, the amendment, (b): in a macro's argument two attributes share `seq` and `column` (the invocation's): the dropped `alignas(16)` must not hide behind the `cerastes::requires` beside it, so all four position fields and the name are compared
// Pre-registered from record 0011 (the amendment of 2026-12-26) before the code
#include <cerastes.h>

#define ID(...) __VA_ARGS__

ID(using T = int * alignas(16); void g(int x) CERASTES_REQUIRES(x > 0);)

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

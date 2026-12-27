// expect: rejected cerastes-unsupported_attribute @ L9
// expect: frontend-warning unattached_attribute @ L9
// mode: c++20
// twin: tests/scalar/attr_allowed_ok_cpp.cpp
// Pins: 0011, the amendment: `using T = int * alignas(16);` is dropped by the front end and applied by g++ (alignof(T) 16, the front end 8)
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

using T = int * alignas(16);

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

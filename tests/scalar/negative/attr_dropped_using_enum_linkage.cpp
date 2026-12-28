// expect: rejected cerastes-unsupported_attribute @ L22
// expect: rejected cerastes-unsupported_attribute @ L24
// expect: frontend-warning attributes_ignored @ L24
// expect: frontend-warning invalid_attribute_location @ L20
// expect: frontend-warning invalid_attribute_location @ L22
// mode: c++20
// twin: tests/scalar/attr_allowed_ok_cpp.cpp
// Pins: 0011, the amendment: an attribute before `using enum` and before `extern "C"` is dropped. `[[maybe_unused]]` before `using enum` is accepted, with a warning. The front end warns at an attribute before `using enum` (EDG bug 0039)
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>
enum class E
{
  a
};
enum class F
{
  b
};

[[maybe_unused]] using enum F;

__attribute__((constructor)) using enum E;

__attribute__((constructor)) extern "C" int g();

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

// expect: rejected cerastes-unsupported_attribute @ L9
// expect: rejected cerastes-unsupported_attribute @ L16
// expect: rejected cerastes-unsupported_attribute @ L20
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute before a static assertion, at file and block scope, is dropped with no diagnostic of the front end at all. The `[[maybe_unused]]` and `unused` lines are on the list and are accepted. Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code. The last line, added after the code: a `gnu::` spelling that the front end knows is `unsupported_attribute`, not `unrecognized_attribute`
#include <cerastes.h>

__attribute__((constructor)) static_assert(1, "");
[[maybe_unused]] static_assert(1, "");
__attribute__((unused)) static_assert(1, "");

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  __attribute__((constructor)) static_assert(1, "");
  return 1;
}

[[gnu::constructor]] static_assert(1);

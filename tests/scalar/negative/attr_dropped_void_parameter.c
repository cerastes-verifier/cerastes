// expect: rejected cerastes-unsupported_attribute @ L9
// expect: frontend-warning wrong_entity_for_attribute @ L9
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute of the `(void)` parameter list is dropped
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

void g(__attribute__((constructor)) void);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

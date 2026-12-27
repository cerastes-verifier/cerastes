// expect: rejected cerastes-unsupported_attribute @ L13
// expect: frontend-warning wrong_entity_for_attribute @ L13
// mode: c23
// c-only: a compound literal is C's
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute on the type-id of a compound literal is dropped
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  (void)(int __attribute__((constructor))){0};
  return 1;
}

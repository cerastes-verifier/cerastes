// expect: rejected cerastes-unsupported_attribute @ L14
// expect: frontend-warning wrong_entity_for_attribute @ L14
// expect: rejected cerastes-unsupported_attribute @ L15
// expect: frontend-warning wrong_entity_for_attribute @ L15
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute on a type-id, under `sizeof` and in a cast, is dropped
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(int __attribute__((constructor)));
  (void)(int __attribute__((constructor)))1;
  return 1;
}

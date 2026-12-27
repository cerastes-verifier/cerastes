// expect: rejected cerastes-unsupported_attribute @ L11
// expect: frontend-warning attributes_with_no_decl @ L11
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute-declaration at class scope is dropped
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

struct S
{
  __attribute__((constructor));
  int m;
};

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

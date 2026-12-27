// expect: rejected cerastes-unsupported_attribute @ L15
// expect: frontend-warning unattached_attribute @ L15
// expect: rejected cerastes-unsupported_attribute @ L16
// expect: frontend-warning unattached_attribute @ L16
// expect: rejected cerastes-unrecognized_attribute @ L17
// expect: rejected cerastes-unsupported_attribute @ L18
// expect: frontend-warning unattached_attribute @ L18
// expect: frontend-warning unattached_attribute @ L19
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute around a class or an enumeration that has no declarator is dropped, before the keyword and after the closing brace. The `unused` line is on the list and is accepted (its warning is EDG's): a refusal of it adds a report
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

__attribute__((constructor)) struct S;
__attribute__((constructor)) enum E1 { a1 };
struct S2 { int m; } [[nosuch::a]];
enum E2 { a2 } __attribute__((constructor));
enum E3 { a3 } __attribute__((unused));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

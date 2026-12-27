// expect: rejected cerastes-unsupported_attribute @ L10
// expect: frontend-warning set_but_not_used @ L15
// expect: frontend-warning assign_where_compare_meant @ L16
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: the last gate is switched off by an error only: an unrelated warning is no report, the dropped attribute is still refused
// Pre-registered from record 0011 (the amendment of 2026-12-26) before the code
#include <cerastes.h>

__attribute__((constructor)) static_assert(1, "");

int f(int a)
    CERASTES_ENSURES(r, r == 1)
{
  int y = 0;
  a && (y = 2);
  return 1;
}

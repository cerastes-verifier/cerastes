// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (S15; question 1521; was `fnptr_cell_reject_const_param_address.c`, 0076 item 2): a `const` function-pointer parameter and a `const` local of a contract type whose address is taken are accepted and frozen
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

[[maybe_unused]] static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int param(int (*const p)(int)) { (void)&p; return p != NULL; }

int contract_local(limit_fn *q)
{
  limit_fn *const p = q; (void)&p;
  return p != NULL;
}

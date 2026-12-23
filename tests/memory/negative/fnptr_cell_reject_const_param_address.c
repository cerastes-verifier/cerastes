// expect: rejected cerastes-unsupported_type @ L19
// expect: rejected cerastes-unsupported_type @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_address_taken.c
// Pins: record 0076 item 2, Not built (S15; question 743 (b)): a `const` function-pointer parameter and a `const` local of a contract type whose address is taken stay refused (each declaration and `&p` on one line)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

[[maybe_unused]] static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int param(int (*const p)(int)) { (void)&p; return p != NULL; }  // <- here

int contract_local(limit_fn *q)
{
  limit_fn *const p = q; (void)&p;  // <- here
  return p != NULL;
}

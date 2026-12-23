// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_call.c
// Pins: R6: a designator in a quantifier's function
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PURE bool is_inc(int i, unop_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] == inc;
}

int use(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_forall(is_inc, t, 2))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}

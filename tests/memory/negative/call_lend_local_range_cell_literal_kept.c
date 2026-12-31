// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/call_lend_local_range_cell_literal.c
// Pins: the twin: the callee keeps the parameter's cell, in a function that holds a string literal
// Pre-registered from record 0086 items 3 and 4 as amended by question 2234 (S19 Part A), before the run of its binary
#include <cerastes.h>
#include <stddef.h>

void range_then_cell(int *a, int n, int *p)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n) && cerastes_owns(*p))
    CERASTES_ENSURES(n >= 0 && cerastes_owns_range(a, n));

void owned(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)"x"[0];
  int a[2] = {0, 0};
  range_then_cell(a, 2, p);
  a[0] = 1;
}

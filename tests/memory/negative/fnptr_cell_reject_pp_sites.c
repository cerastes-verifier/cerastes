// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L40
// expect: rejected cerastes-unsupported_expression @ L45
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L61
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp_sites.c
// Pins: record 0076 item 3 (C2): a `K1 **` where a `K2 **` is expected, one per function: an argument, an assignment, a `return`, an arm of `?:`, `==`, `!=` against the plain type, and a `K1 ***` (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int take_other(other_fn **pp)
{
  return pp != NULL;
}

int as_argument(first_fn **a)
{
  return take_other(a);  // <- here
}

int as_assignment(first_fn **a, other_fn **b)
{
  b = a;  // <- here
  return b != NULL;
}

other_fn **as_return(first_fn **a)
{
  return a;  // <- here
}

int as_arm(int c, first_fn **a, other_fn **b)
{
  first_fn **d = c != 0 ? a : b;  // <- here
  return d != NULL;
}

int as_equal(first_fn **a, other_fn **b)
{
  return a == b;  // <- here
}

int as_not_equal(first_fn **a, int (**b)(int))
{
  return a != b;  // <- here
}

int as_depth_three(first_fn **a)
{
  other_fn ***t = &a;  // <- here
  return t != NULL;
}

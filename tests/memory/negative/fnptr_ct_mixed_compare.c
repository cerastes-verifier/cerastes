// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_same_type.c
// Pins: record 0076 item 3 (M8): an arm of `?:`, and an operand of `==` and `!=`, of another function type is refused: another contract type, and the plain type
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int as_arm(int c, first_fn *f, other_fn *g)
{
  first_fn *p = c != 0 ? f : g;  // <- here
  return p != NULL;
}

int as_equal(first_fn *f, other_fn *g)
{
  return f == g;  // <- here
}

int as_not_equal(first_fn *f, other_fn *g)
{
  return f != g;  // <- here
}

int plain_equal(first_fn *f, int (*g)(int))
{
  return f == g;  // <- here
}

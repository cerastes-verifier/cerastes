// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_same_type.c
// Pins: record 0076 item 3 (M8): two contract types with one signature and one text are two types: a value of one is refused for the other as an argument, an initializer and an assigned value, one per function
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int take_other(other_fn *g)
{
  return g != NULL;
}

int as_argument(first_fn *f)
{
  return take_other(f);  // <- here
}

int as_initializer(first_fn *f)
{
  other_fn *g = f;  // <- here
  return g != NULL;
}

int as_assignment(first_fn *f, other_fn *g)
{
  g = f;  // <- here
  return g != NULL;
}

// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_const_tab_two_types.c
// Pins: R3 R7 advisor (b): the element's K is the table's: `K2 *p = t1[0];` and `return t1[0];` are refused
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int plain_fn(int x);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

static low_fn *const t1[1] = {one};
static plain_fn *const t2[1] = {one};

int as_initializer(void)
{
  plain_fn *p = t1[0];  // <- here
  return p != NULL && t2[0] != NULL;
}

static plain_fn *as_result(void)
{
  return t1[0];  // <- also
}

int use(void)
{
  return as_result() != NULL;
}

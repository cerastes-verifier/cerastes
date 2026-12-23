// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_matrix_row_parameter.c
// Pins: R3 D1 advisor (d): a matrix given to a row parameter of another K
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

static int take(other_fn *t[][2])
{
  return t[0][0] != NULL;
}

int use(void)
{
  low_fn *m[1][2] = {{one, one}};
  return take(m);  // <- here
}

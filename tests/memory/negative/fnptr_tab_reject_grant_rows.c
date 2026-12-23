// expect: rejected cerastes-function_pointer_recursion @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_grant_rows_nothing.c
// Pins: R8 D1 advisor (f): a range over the rows of a matrix grants each element
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

void fire(unop_fn *t[][2], int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));

static int handler(int x)
{
  unop_fn *m[1][2] = {{NULL, NULL}};
  fire(m, 1);
  return x;
}

int use(void)
{
  unop_fn *h[1] = {handler};  // <- here
  return h[0] != NULL;
}

// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_reads.c
// Pins: R10: a table converted to `void *`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  unop_fn *a[2] = {inc, inc};
  return (void *)a != NULL;  // <- here
}

// expect: error overflow @ L13
// mode: c23, c++20
// twin: tests/memory/heap_array_count_types.c
// Pins: 0065 item 16 and trap T9 (the count's rows come before the view): `n + 1` with `0 <= n` and no upper bound is a signed addition that may overflow (the count is a sum, an expression that is not a product): `overflow` at the product or the conversion, one error (the rows are encoded through `expr()` under record 0022, so the block is never created for the wrong count)
// Pre-registered from record 0065 item 16 (T9), before any run; one error at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n)
{
  int *p = (int *)malloc((n + 1) * sizeof(int));  // <- here
  free(p);
  return 0;
}

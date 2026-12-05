// expect: error overflow @ L13
// mode: c23, c++20
// twin: tests/memory/heap_array_count_types.c
// Pins: 0065 item 16 and trap T9 (the count's rows come before the view): a `long long` count with `0 <= n` and no upper bound: converted to `size_t` it can be 2^63 - 1, and `* 4` then wraps: `overflow` at the product or the conversion, one error (the rows are encoded through `expr()` under record 0022, so the block is never created for the wrong count)
// Pre-registered from record 0065 item 16 (T9), before any run; one error at the marked line; UNSURE: whether the front end's product (a `long long` times `sizeof`, under a cast to `size_t`) is reported as `overflow` or as `conversion` (a `long long` to `size_t` of a nonnegative value fits, so overflow of the product is the row I expect)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(long long n)
    CERASTES_REQUIRES(0 <= n)
{
  int *p = (int *)malloc(n * sizeof(int));  // <- here
  free(p);
  return 0;
}

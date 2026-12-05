// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/memory/heap_array_count_types.c
// Pins: 0065 item 16 and trap T9 (the count's rows come before the view): a written `(size_t)n` of an `int` with no bound: the cast is the conversion row: `conversion` at the product or the conversion, one error (the rows are encoded through `expr()` under record 0022, so the block is never created for the wrong count)
// Pre-registered from record 0065 item 16 (T9), before any run; one error at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
{
  int *p = (int *)malloc((size_t)n * sizeof(int));  // <- here
  free(p);
  return 0;
}

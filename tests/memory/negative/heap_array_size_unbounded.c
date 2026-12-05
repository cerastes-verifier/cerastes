// expect: error overflow @ L12
// mode: c23, c++20
// twin: tests/memory/heap_array_count_types.c
// Pins: 0065 item 16 and trap T9: an unbounded `size_t` count: the product `n * sizeof(int)` may wrap, and the argument is encoded through its original expression under record 0022 (nothing wraps), so `overflow` at the product, one error (the count is the mathematical value, so `len == n` is read only from a product that did not wrap; and the row comes before the view, so no `invalid-free` or `leak` follows)
// Pre-registered from record 0065 item 16 (T9), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(size_t n)
{
  int *p = (int *)malloc(n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

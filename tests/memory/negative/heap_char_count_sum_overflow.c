// expect: error overflow @ L12
// mode: c23, c++20
// twin: tests/memory/heap_char_count_unbounded.c
// Pins: 0075 item 16 (c) (the overflow-at-the-boundary twin of heap_char_count_unbounded.c): a bare count `m + 1` with an unbounded `size_t` `m` draws its own `overflow` row (the sum is encoded as written, before the view): `overflow` at the call, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `overflow` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int by_size(size_t m)
{
  char *p = (char *)malloc(m + 1);  // <- here
  free(p);
  return 0;
}

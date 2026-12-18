// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (the off-by-one twin of heap_char_malloc_bare.c): the block of `malloc(n)` has `n` slots, so a store at index `n` is past its end: `out-of-bounds` at the store, one error (as heap_array_index_n.c for `int`)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error; UNSURE whether a `permission` error stands beside it (heap_array_index_n.c's first run showed none)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  p[n] = 9;  // <- here
  int v = p[0];
  free(p);
  return v;
}

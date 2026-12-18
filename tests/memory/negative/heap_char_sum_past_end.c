// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_count_sum.c
// Pins: 0075 item 16 (b) (the off-by-one twin of heap_char_count_sum.c): the block of `malloc(n + 1)` has `n + 1` slots, so the store at index `n + 1` is one past its end: `out-of-bounds` at the store, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int with_nul(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(n + 1);
  if (p == NULL) {
    return -1;
  }
  p[n] = 3;
  p[n + 1] = 4;  // <- here
  int v = p[n];
  free(p);
  return v;
}

// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_count_sum.c
// Pins: 0075 item 16 (b) (the other off-by-one of heap_char_count_sum.c): `malloc(n - 1)` is a block of `n - 1` slots, so the store at index `n - 1` is one past its end: `out-of-bounds` at the store, one error (a count taken as `n` here would verify)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error (`2 <= n`: the block has at least one slot, so the store at `p[0]` is in bounds)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int shrunk(int n)
    CERASTES_REQUIRES(2 <= n && n < 100)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(n - 1);
  if (p == NULL) {
    return -1;
  }
  p[0] = 3;
  p[n - 1] = 4;  // <- here
  int v = p[0];
  free(p);
  return v;
}

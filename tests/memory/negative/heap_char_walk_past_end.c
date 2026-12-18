// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/heap_char_walk_pointer.c
// Pins: 0075 item 16 (b) (the off-by-one twin of heap_char_walk_pointer.c, as heap_array_walk_pointer_past_end.c): the loop runs one step too far (`i <= n`, the invariant widened to `i <= n + 1`, the quantifier dropped), so the last write is `*q = 0` with `q == p + n`, the cell one past the block: the place holds the slots `[0, n)` only: `permission` at the `*`, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: `out-of-bounds` beside or instead, and a second error at the `q++` (heap_array_walk_pointer_past_end.c's UNSURE list)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int walk_zero(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  char *q = p;
  int i = 0;
  CERASTES_INVARIANT(q == p + i && 0 <= i && i <= n + 1)
  CERASTES_DECREASES(n + 1 - i)
  for (; i <= n; i++, q++) {
    *q = 0;  // <- here
  }
  free(p);
  return 0;
}

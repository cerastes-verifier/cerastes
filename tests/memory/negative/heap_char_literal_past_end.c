// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_fill.c
// Pins: 0075 item 16 (b) (the off-by-one twin of heap_char_literal_fill.c): the block of `malloc(16)` has exactly 16 slots (the view's count is the constant), so the store at index 16 is one past its end: `out-of-bounds` at the store, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int lit_malloc(void)
    CERASTES_ENSURES(r, r == -1 || r == 7)
{
  char *p = (char *)malloc(16);
  if (p == NULL) {
    return -1;
  }
  p[15] = 7;
  p[16] = 8;  // <- here
  int v = p[15];
  free(p);
  return v;
}

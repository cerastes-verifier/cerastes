// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_one.c
// Pins: 0075 item 16 (b): `malloc(1)` is one object, not a block of one counted slot beside others: a store at index 1 is outside it: `out-of-bounds` at the store, one error (the `K == 1` side of the `K >= 2` boundary)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int one_malloc(void)
    CERASTES_ENSURES(r, r == 5 || r == -1)
{
  char *p = (char *)malloc(1);
  if (p == NULL) {
    return -1;
  }
  *p = 5;
  p[1] = 6;  // <- here
  int v = *p;
  free(p);
  return v;
}

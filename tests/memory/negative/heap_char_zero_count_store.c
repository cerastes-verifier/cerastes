// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/memory/heap_char_zero_count.c
// Pins: 0075 item 16 (c): a count of 0 gives a block of length 0 (the result may be non-null), so `p[0] = 1` is past its end: `out-of-bounds` at the store, one error (as heap_array_zero_count_store.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int empty_block(int n)
    CERASTES_REQUIRES(n == 0)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = (char *)malloc(n);
  if (p != NULL) {
    p[0] = 1;  // <- here
  }
  free(p);
  return 0;
}

// expect: error uninitialized @ L18
// mode: c23, c++20
// twin: tests/memory/heap_char_fill_loop.c
// Pins: 0075 item 16 (b) and 0047 item 8: `malloc(n)` gives a block whose cells hold no value yet: a read of `p[0]` before any write is `uninitialized`, one error (as heap_array_read_before_write.c); the block of `calloc` has the zero line instead (heap_char_calloc_n1.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `uninitialized` at the read, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 127)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  int v = p[0];  // <- here
  free(p);
  return v;
}

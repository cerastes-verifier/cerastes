// expect: error lifetime @ L20
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) and 0065 item 17 (trap T1): a read `p[1]` of a character block after `free(p)`: `lifetime` at the read, one error (as heap_array_read_after_free.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `lifetime` at the read, one error; UNSURE whether the report is `lifetime` or `permission` (heap_array_read_after_free.c was corrected once to `lifetime`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int bare_char(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r <= 127)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 7;
  free(p);
  int v = p[1];  // <- here
  return v;
}

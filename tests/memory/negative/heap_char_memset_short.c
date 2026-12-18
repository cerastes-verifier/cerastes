// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_memset_zero.c
// Pins: 0075 item 16 (b) with item 14 (the off-by-one twin of heap_char_memset_zero.c): `memset(p, 0, n + 1)` asks for `owns_range(p, n + 1)` of a block of `n` slots: `permission` at the call, one error (as string_memcpy_short_dest.c for an array)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: `out-of-bounds` beside or instead
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int cleared(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  memset(p, 0, n + 1);  // <- here
  free(p);
  return 0;
}

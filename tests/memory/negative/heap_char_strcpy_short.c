// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_strcpy_into.c
// Pins: 0075 item 14 (as string_strcpy_short_dest.c) over a heap block: the block may hold fewer than the 4 bytes of `"abc"` (`1 <= n`), so `owns_range(dst, strlen(src) + 1)` is not held: `permission` at the call, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: `out-of-bounds` (the block's bound row) beside or instead
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int copy_in(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *buf = (char *)malloc(n);
  if (buf == NULL) {
    return -1;
  }
  strcpy(buf, "abc");  // <- here
  free(buf);
  return 0;
}

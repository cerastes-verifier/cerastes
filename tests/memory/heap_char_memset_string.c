// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (e) with item 14: after `memset(p, 0, n)` of a `malloc(n)` block with `1 <= n` the block's first cell is a ground zero term, so `strlen(p)` is 0; the string share is given back and the block freed
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: whether `memset`'s quantified row gives the string call's ground zero term without a read of a slot first (heap_char_memset_zero.c reads two): if not, the program reads `p[0]` before `strlen` and the reason goes in this header
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int cleared_string(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  memset(p, 0, n);
  size_t len = strlen(p);
  CERASTES_CHECK(len == 0);
  (void)len;
  free(p);
  return 0;
}

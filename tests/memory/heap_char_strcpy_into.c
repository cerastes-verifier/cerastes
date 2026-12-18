// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b) with item 14 (the block as a range for a call): `strcpy(buf, "abc")` into a `malloc(n)` block with `4 <= n` (the call needs `owns_range(buf, strlen(src) + 1)`, which the counted block gives), then `strlen(buf)` is 3 (the strcpy's ground row for the terminator) and the block is freed
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: (a) a pointer local initialized from a counted block as the destination range of a trusted byte-range callee (the route is heap_array_borrow.c's, for `int`), (b) `strlen` over the block after the call (the root `HeapBlock` and strcpy's ensures)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int copy_in(int n)
    CERASTES_REQUIRES(4 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *buf = (char *)malloc(n);
  if (buf == NULL) {
    return -1;
  }
  strcpy(buf, "abc");
  size_t len = strlen(buf);
  CERASTES_CHECK(len == 3);
  free(buf);
  return (int)len;
}

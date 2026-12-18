// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (e): the string argument over a block may be `p + 1` (the bound pointer is read as for an array: the ghost is the distance from offset 1 to the first zero): `strlen(p + 1)` of a `calloc(n, 1)` block with `2 <= n` is 0
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int tail_string(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  size_t len = strlen(p + 1);
  CERASTES_CHECK(len == 0);
  (void)len;
  free(p);
  return 0;
}

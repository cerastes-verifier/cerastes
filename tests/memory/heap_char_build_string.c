// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (e) (a `malloc` block holds no values: the ground term of a zero cell is a store, S61 (d)): `malloc(n)`, the stores `'a'`, `'b'`, `0` at the first three slots, then `strlen(p)` is 2 and the block is freed (the string share is given back)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: `(int)len` (the conversion row from `size_t` holds for the length 2)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int build(int n)
    CERASTES_REQUIRES(3 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 2)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 'a';
  p[1] = 'b';
  p[2] = 0;
  size_t len = strlen(p);
  CERASTES_CHECK(len == 2);
  free(p);
  return (int)len;
}

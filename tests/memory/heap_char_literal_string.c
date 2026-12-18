// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (b), (e): a string built in a `malloc(8)` block (the literal count): `'a'`, `'b'`, `'c'`, `0` stored at the first four slots, `strlen(p)` is 3 (the root `HeapBlock`, the ground term of the stored zero), and the block is freed
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int lit_string(void)
    CERASTES_ENSURES(r, r == -1 || r == 3)
{
  char *p = (char *)malloc(8);
  if (p == NULL) {
    return -1;
  }
  p[0] = 'a';
  p[1] = 'b';
  p[2] = 'c';
  p[3] = 0;
  size_t len = strlen(p);
  CERASTES_CHECK(len == 3);
  free(p);
  return (int)len;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (e) (the string root `HeapBlock`, S61 (d)): `strlen(p)` of a `calloc(n, 1)` block with `1 <= n` is 0 (the zero row is the ground term of a zero cell: the call's terminator row holds), the block is then freed (the string share is given back); `calloc(n, sizeof(char))` the same
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the time (S61 (d)'s hand-written fixture took 3.7 s per function)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int empty_string(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  size_t len = strlen(p);
  CERASTES_CHECK(len == 0);
  (void)len;
  free(p);
  return 0;
}

int empty_string_sizeof(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *q = (char *)calloc(n, sizeof(char));
  if (q == NULL) {
    return -1;
  }
  size_t len = strlen(q);
  CERASTES_CHECK(len == 0);
  (void)len;
  free(q);
  return 0;
}

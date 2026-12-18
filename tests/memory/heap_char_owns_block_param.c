// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 16 (f) and 0065 item 17 (il-analyst-h section 5, point (2)): an uncounted `owns_block(q)` parameter (it means ONE object) called with a one-object `char` block verifies (the one-object view states `len == 1`), in a unit that also holds a counted `char` block (so `char` is array-allocated): `consume_one` frees the object, `keep_many` frees its own counted block
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; verifies in both modes; UNSURE: the callee's `free(q)` under the whole-block free view (rows over `[0, len(block_of(q)))`) with `len == 1` from the requires (heap_consume.c's shape for a structure)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void consume_one(char *q)
    CERASTES_REQUIRES(cerastes_owns_block(q))
{
  free(q);
}

int give_one(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *p = (char *)malloc(sizeof(char));
  if (p == NULL) {
    return -1;
  }
  *p = 5;
  consume_one(p);
  return 0;
}

int keep_many(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *q = (char *)malloc(n);
  if (q == NULL) {
    return -1;
  }
  q[0] = 5;
  free(q);
  return 0;
}

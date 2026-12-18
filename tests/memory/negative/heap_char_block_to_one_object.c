// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/heap_char_owns_block_param.c
// Pins: 0075 item 16 (f) and 0065 item 17 (il-analyst-h section 5, point (2); as heap_array_block_to_one_object.c): a COUNTED `char` block passed to the uncounted `owns_block(q)` parameter, which means one object: `permission` ("passes `p`, which may be an array of objects, where one object is owned") at the call, one error; the first slot is written so the callee's cell is initialized
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `permission` at the marked line, one error; UNSURE: `uninitialized` beside it (heap_array_block_to_one_object.c reported both, its callee reads an unwritten cell)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void consume_one(char *q)
    CERASTES_REQUIRES(cerastes_owns_block(q))
{
  free(q);
}

int give_many(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return -1;
  }
  p[0] = 5;
  consume_one(p);  // <- here
  return 0;
}

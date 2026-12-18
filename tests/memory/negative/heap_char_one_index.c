// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/memory/heap_char_one_and_n.c
// Pins: 0075 item 16 (f) (trap T3 for `char`, as heap_array_one_object_index.c): one unit holds a counted `char` block and a one-object one; the one-object call keeps its own view (`len == 1`), so a store at index 1 of the one-object block is outside it: `out-of-bounds` at the store, one error (if the view cache shared the counted view this would verify)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `out-of-bounds` at the marked line, one error; UNSURE whether the array-allocated unit adds a `permission` error at the same line (heap_array_one_object_index.c)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int one(void)
    CERASTES_ENSURES(r, r == 3 || r == -1)
{
  char *p = (char *)malloc(sizeof(char));
  if (p == NULL) {
    return -1;
  }
  *p = 3;
  p[1] = 5;  // <- here
  int v = *p;
  free(p);
  return v;
}

int many(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 4 || r == -1)
{
  char *q = (char *)malloc(n);
  if (q == NULL) {
    return -1;
  }
  q[0] = 4;
  int w = q[0];
  free(q);
  return w;
}

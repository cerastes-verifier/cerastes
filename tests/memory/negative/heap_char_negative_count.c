// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/memory/heap_char_count_types.c
// Pins: 0075 item 16 (c): a negative `int` count draws record 0022's `conversion` row at its conversion to `size_t` (the count is encoded through the ordinary expression path before the view), as for `int` blocks (heap_array_negative_count.c): `conversion` at the call, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `conversion` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
{
  char *p = (char *)malloc(n);  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_calloc.c
// Pins: 0075 item 16 (d): the last slot of a `calloc(16, 1)` block is 0, so the claim that it is non-zero fails at the check, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int lit_calloc(void)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(16, 1);
  if (p == NULL) {
    return -1;
  }
  int last = p[15];
  CERASTES_CHECK(last != 0);  // <- here
  free(p);
  return last;
}

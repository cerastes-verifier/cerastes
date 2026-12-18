// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_n1.c
// Pins: 0075 item 16 (d) (the wrong-value twin of heap_char_calloc_n1.c, as heap_calloc_int_wrong.c): the zero line says 0, not 1: `check(v == 1)` after reading `p[0]` of a `calloc(n, 1)` block fails at the check, one error
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; `check` at the marked line, one error
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int zero_char(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return -1;
  }
  int v = p[0];
  CERASTES_CHECK(v == 1);  // <- here
  free(p);
  return v;
}

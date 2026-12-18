// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_char_calloc_n1.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `calloc(n, 2)` for a `char *` (T2: the element size is a constant other than 1; `calloc(n, 1)` is heap_char_calloc_n1.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  char *p = (char *)calloc(n, 2);  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

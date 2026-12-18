// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `malloc(w * h)`: a bare count that is itself a product is a count of more than one factor (0065 item 16): the user names it first (`size_t n = w * h;`)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int w, int h)
    CERASTES_REQUIRES(0 <= w && w <= 10 && 0 <= h && h <= 10)
{
  char *p = (char *)malloc(w * h);  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `malloc(strlen(s) + 1)`: a call in a bare count is read twice (D-H3): the user writes `size_t len = strlen(s) + 1;` first
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  char *p = (char *)malloc(strlen(s) + 1);  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

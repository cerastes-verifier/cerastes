// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_mul.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `(char *)malloc(n * sizeof(int))`: the `sizeof` of another type than the cast's pointee (H1's refusal, now reached for a character pointee)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  char *p = (char *)malloc(n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

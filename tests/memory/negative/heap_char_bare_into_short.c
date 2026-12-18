// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `(short *)malloc(n)`: a bare count is a byte count and a counted block only for a CHARACTER target (the same call into an `int *` stays heap_array_size_bare_int.c's refusal)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  short *p = (short *)malloc(n);  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

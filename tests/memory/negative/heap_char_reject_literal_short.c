// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_fill.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `(short *)malloc(16)`: a literal count is built for a CHARACTER target only; any other target keeps today's refusal (as reject_malloc_size_wrong_constant.c for `int`)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  short *p = (short *)malloc(16);  // <- here
  free(p);
  return 0;
}

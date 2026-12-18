// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_calloc.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `calloc(16, 2)` for a `char *`: two constants whose element size is not 1 (a counted `calloc` takes the element size `1` or `sizeof(T)` of the character type): the constant product 32 is not the pointer's one byte
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  char *p = (char *)calloc(16, 2);  // <- here
  free(p);
  return 0;
}

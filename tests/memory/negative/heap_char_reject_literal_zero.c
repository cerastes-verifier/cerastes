// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/heap_char_literal_fill.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `malloc(0)` for a character target: the literal count 0 stays refused (a literal count is built for `K >= 2`; `K == 0` keeps the text `a constant allocation size other than sizeof(T)`)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  char *p = (char *)malloc(0);  // <- here
  free(p);
  return 0;
}

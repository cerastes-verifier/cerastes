// expect: error leak @ L15
// mode: c23, c++20
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `(const char *)malloc(n)`: the result converted to a pointer to a `const` object is refused (S15), as char_reject_malloc_const_cast.c for `int`.  Since record 0078 item 3 (S15, question 1522): the cast of an allocation to a pointer to `const` is accepted; the block is never freed
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  const char *p = (const char *)malloc(n);
  return p == 0;
}

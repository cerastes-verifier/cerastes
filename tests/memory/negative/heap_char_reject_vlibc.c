// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: vlibc_malloc creates no C++ objects (record 0050 item 7)
// twin: tests/memory/heap_char_malloc_bare.c
// Pins: 0075 item 16 (b) (a form Part H does not build: refused at the call's C line with its own text, never approximated, invariant 3; home M8): `vlibc_malloc(n)`: a counted allocation through vlibc's allocator is M8 for every spelling (as heap_array_vlibc_malloc_count.c)
// Pre-registered from record 0075 item 16 ("Amended before H's code"), before any run; rejected cerastes-unsupported_expression at the marked line
#include <vlibc/stdlib.h>
#include <cerastes.h>
#include <stddef.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  char *p = (char *)vlibc_malloc(n);  // <- here
  if (p == NULL) {
    return -1;
  }
  vlibc_free(p);
  return 0;
}

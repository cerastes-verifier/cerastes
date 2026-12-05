// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/heap_malloc_free.c
// Pins: 0047 item 11, 0065 item 1 (amended 2026-12-04): an allocation size that is a bare variable (`malloc(n)`); stays rejected, M8 (the accepted counted spelling is `(T *)malloc(n * sizeof(T))`, record 0065 item 16)
// Pre-registered from record 0047 item 11: rejected unsupported_expression at the marked line
#include <cerastes.h>
#include <stdlib.h>

int f(unsigned long n)
{
  int *p = (int *)malloc(n);  // <- here
  free(p);
  return 0;
}

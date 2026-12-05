// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/heap_malloc_free.c
// Pins: 0047 item 11, 0065 item 1 (amended 2026-12-04): an allocation size other than sizeof(T) (`2 * sizeof(int)`, a literal count: the accepted counted spelling takes a non-constant count); stays rejected, M8
// Pre-registered from record 0047 item 11: rejected unsupported_expression at the marked line
#include <cerastes.h>
#include <stdlib.h>

int f(void)
{
  int *p = (int *)malloc(2 * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

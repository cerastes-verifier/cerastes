// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/heap_malloc_free.c
// Pins: 0047 item 11, 0065 item 1 (amended 2026-12-04): a constant size other than the front end's sizeof(int) (8 is not 4); stays rejected, M8
// Pre-registered from record 0047 item 11: rejected unsupported_expression at the marked line
#include <cerastes.h>
#include <stdlib.h>

int f(void)
{
  int *p = (int *)malloc(8);  // <- here
  free(p);
  return 0;
}

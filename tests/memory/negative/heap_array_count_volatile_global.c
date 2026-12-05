// expect: rejected cerastes-unsupported_type @ L10
// mode: c23, c++20
// twin: tests/memory/heap_array_fill_read.c
// Pins: 0065 item 16 (a `volatile` count is refused) and decision 0010 item 2: a `volatile int` global is refused where it is declared, `unsupported_type` at the declaration's line, not at the allocation
// Pre-registered from record 0065 item 16 and decision 0010 item 2, before any run; the declaration's line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

volatile int vg = 4;  // <- here

int f(void)
{
  int *p = (int *)malloc(vg * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

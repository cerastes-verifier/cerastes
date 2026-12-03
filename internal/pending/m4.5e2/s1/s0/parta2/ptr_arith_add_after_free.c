// expect: error lifetime @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_arith_heap_one_past.c
// Pins: 0065 item 2 and 0028 item 3a: p + 1 after free(p) uses a pointer whose object ended: lifetime, the row before the bound row
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

#include <stdlib.h>

int after_free(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  free(p);
  [[maybe_unused]] int *e = p + 1;  // <- here
  return 0;
}

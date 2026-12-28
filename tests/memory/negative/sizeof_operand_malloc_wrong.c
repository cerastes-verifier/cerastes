// expect: error out-of-bounds @ L15
// c-only: the conversion from `void*` without a cast is C
// twin: tests/memory/sizeof_operand_malloc.c
// Pins: record 0084 C7, the must-fail side of sizeof_operand_malloc.c: the accepted operand keeps the compilers' size, so an index past it is reported
#include <stdlib.h>
#include <cerastes.h>

int of_an_array(void)
{
  int n = 4;
  int* p = malloc((size_t)n * sizeof(int));
  if (p == NULL) {
    return 7;
  }
  p[4] = 7;
  free(p);
  return 7;
}

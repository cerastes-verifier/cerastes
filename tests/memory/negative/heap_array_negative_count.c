// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/memory/heap_array_count_types.c
// Pins: 0065 item 16: a negative `int` count draws record 0022's `conversion` row at its conversion to `size_t` (no `0 <= n` row is added): `conversion` at the product, one error; the product itself cannot wrap for an `int` count, so no `overflow`
// Pre-registered from record 0065 item 16, before any run; conversion at the marked line, one error; UNSURE whether the report is at the conversion of `n` (the operand) or at the product, both on this line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int first_slot(int n)
{
  int *p = (int *)malloc(n * sizeof(int));  // <- here
  if (p == NULL) {
    return -1;
  }
  free(p);
  return 0;
}

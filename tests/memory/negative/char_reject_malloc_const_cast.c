// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/heap_malloc_free.c
// Pins: Commit R's audit (should-fix 2; home S15): the result of malloc converted to a pointer to a const object is refused ("decision 0047 item 2: const objects: S15")
// Pre-registered from record 0075 "Not built", before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  const int *p = (const int *)malloc(sizeof(int));  // <- here
  return p == 0;
}

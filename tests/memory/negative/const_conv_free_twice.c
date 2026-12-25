// expect: error invalid-free @ L14
// mode: c23, c++20
// twin: tests/memory/const_conv_alloc_const.c
// Pins: `free` through a cast from a pointer to `const` ends the allocation: a second one fails
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void f(void)
{
  const int *p = (const int *)malloc(sizeof(int));
  free((void *)p);
  free((void *)p);  // <- here
}

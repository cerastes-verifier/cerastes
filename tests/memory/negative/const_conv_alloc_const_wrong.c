// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_alloc_const.c
// Pins: a block behind an allocation cast to a pointer to `const` holds what was written through the cast back
// Pre-registered from record 0078 item 3 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int use(void)
{
  const int *p = (const int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *(int *)p = 3;
  int v = *p;
  free((void *)p);
  CERASTES_CHECK(v == 4);  // <- here
  return v;
}

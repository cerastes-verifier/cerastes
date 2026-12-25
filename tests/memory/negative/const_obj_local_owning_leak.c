// expect: error leak @ L14
// mode: c23, c++20
// twin: tests/memory/const_obj_local_owning.c
// Pins: a `const` `owning` pointer whose address is taken and which is not freed still holds its block at the `return`
// Pre-registered from record 0078 item 2 (Part L), before any run of the encoder gate
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  return 0;  // <- here
}

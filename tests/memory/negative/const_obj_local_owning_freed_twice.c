// expect: error invalid-free @ L14
// mode: c23, c++20
// twin: tests/memory/const_obj_local_owning.c
// Pins: the block of a `const` `owning` pointer is freed twice: the second `free` finds no token
// Pre-registered from record 0078 item 2 (Part L), before any run of the encoder gate
#include <cerastes.h>
#include <stdlib.h>

void f(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  free(p);
  free(p);  // <- here
}

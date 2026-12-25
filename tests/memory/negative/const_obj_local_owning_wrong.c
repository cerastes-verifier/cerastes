// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_local_owning.c
// Pins: the block of a `const` `owning` pointer holds what was stored, not another value
// Pre-registered from record 0078 item 2 (Part L), before any run of the encoder gate
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

void f(void)
{
  CERASTES_OWNING int *const p = (int *)malloc(sizeof(int));
  (void)&p;
  if (p != NULL) {
    *p = 1;
    CERASTES_CHECK(*p == 2);  // <- here
  }
  free(p);
}

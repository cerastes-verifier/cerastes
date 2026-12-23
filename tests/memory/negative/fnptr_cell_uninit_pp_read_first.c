// expect: error uninitialized @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_uninit_pp.c
// Pins: C9.6: the `ref_to_uninit` cell may have no value on entry: a read before a write is reported
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int peek(first_fn **pp CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp))
{
  return *pp != NULL;  // <- here
}

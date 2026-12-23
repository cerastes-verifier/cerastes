// expect: rejected cerastes-unsupported_annotation @ L14
// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_cell.c
// Pins: 749: `owns` over a `K *const *`, as over a `const int *`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

int f(unop const *pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))  // <- here
    CERASTES_ENSURES(r, cerastes_owns(*pp))  // <- also
{
  return *pp != NULL;
}

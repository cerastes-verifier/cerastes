// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_int_block.c
// Pins: 0069 item 8 (a wrong value over an `int` block): `create_int` claims a value different from the one it stores
// Pre-registered from record 0069 item 8, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PREDICATE bool ival(int *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int ival_value(int *p)
    CERASTES_REQUIRES(ival(p))
{
  return cerastes_unfolding(ival(p), *p);
}

int *create_int(int v)
    CERASTES_ENSURES(r, ival(r) && ival_value(r) != v)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = v;
  CERASTES_FOLD(ival(p));
  return p;  // <- here
}

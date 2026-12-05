// expect: rejected cerastes-predicate @ L8
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: `owns`, and likewise `reads` and `live`, in a body; the three share the gate `body is exactly return cerastes_owns_block(p);`, so only `owns` is pinned): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; `cerastes_owns(*p)` in a body (an instance would need a liveness amount as a parameter)
#include <cerastes.h>

CERASTES_PREDICATE bool int_owned(int *p)  // <- here
{
  return cerastes_owns(*p);
}

void use(int *p)
    CERASTES_REQUIRES(int_owned(p))
{
  (void)p;
}

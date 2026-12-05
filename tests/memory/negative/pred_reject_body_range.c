// expect: rejected cerastes-predicate @ L8
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: ranges in a body; M4.5f3's record may take one if M4.6's strings need it): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a range atom in a body
#include <cerastes.h>

CERASTES_PREDICATE bool four_ints(int *p)  // <- here
{
  return cerastes_owns_range(p, 4);
}

void use(int *p)
    CERASTES_REQUIRES(four_ints(p))
{
  (void)p;
}

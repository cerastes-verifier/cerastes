// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M8): an instance whose pointer parameter is marked `ref_to_uninit` (`must_init`, `not_invalidating` and `restrict` share the marker check and are not pinned apart)
// Pre-registered from record 0069 item 4, before any run; an instance whose pointer parameter is marked `ref_to_uninit` (`must_init`, `not_invalidating` and `restrict` share the marker check and are not pinned apart); the tag is settled by record 0069 item 4 (`unsupported_annotation` at the instance, the tag of 0047 item 4's same-root rules in `finish_atoms`); the line is the clause's, which holds the instance
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cell(c))  // <- here
{
  (void)c;
}

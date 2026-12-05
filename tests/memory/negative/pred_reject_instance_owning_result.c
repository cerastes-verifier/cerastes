// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M8): an instance of an `owning` result
// Pre-registered from record 0069 item 4, before any run; an instance of an `owning` result; the tag is settled by record 0069 item 4 (`unsupported_annotation` at the instance, the tag of 0047 item 4's same-root rules in `finish_atoms`); the line is the clause's, which holds the instance
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_OWNING struct cell *make(void)
    CERASTES_ENSURES(r, cell(r))  // <- here
{
  return NULL;
}

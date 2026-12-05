// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2): an atom (`cerastes_owns_block(c)`) beside an instance in one contract: the liveness line would give more than `write` on one cell
// Pre-registered from record 0069 item 4, before any run; an atom (`cerastes_owns_block(c)`) beside an instance in one contract: the liveness line would give more than `write` on one cell; the tag is settled by record 0069 item 4 (`unsupported_annotation` at the instance, the tag of 0047 item 4's same-root rules in `finish_atoms`); the line is the clause's, which holds the instance
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cerastes_owns_block(c))  // <- here
{
  (void)c;
}

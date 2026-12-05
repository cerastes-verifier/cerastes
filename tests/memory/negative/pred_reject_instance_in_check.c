// expect: rejected cerastes-call_in_annotation @ L22
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M8: an instance in a `check`; the plan's section 1 F2 line: an instance in a `check` keeps `call_in_annotation` at the call)
// Pre-registered from record 0069 item 4, before any run; an instance in a `check`; the tag is settled by record 0069 item 1 (a predicate named in a `check` keeps `call_in_annotation` at the call)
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
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_CHECK(cell(c));  // <- here
}

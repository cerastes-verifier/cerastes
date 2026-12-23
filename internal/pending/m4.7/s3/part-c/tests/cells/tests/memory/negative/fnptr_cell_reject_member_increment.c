// expect: rejected cerastes-unsupported_expression @ L20
// expect: frontend-warning nonobject_pointer_arithmetic @ L20
// mode: c23
// c-only: C++ forbids it in the front end
// twin: tests/memory/fnptr_cell_member_contract.c
// Pins: record 0076 item 2: increment of a member (as `fnptr_reject_increment.c`)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

void bump(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->cb++;  // <- here
}

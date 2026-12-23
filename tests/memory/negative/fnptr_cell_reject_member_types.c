// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L39
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_types_same.c
// Pins: record 0076 item 3: a value of one contract type is refused for a member of another, in an initializer, an assignment and a load (the front end takes all three); one per function
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct slot {
  first_fn *f;
};

int as_initializer(other_fn *g)
{
  struct slot s = {g};  // <- here
  return s.f != NULL;
}

void as_assignment(struct slot *s, other_fn *g)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->f = g;  // <- here
}

int as_load(struct slot *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s))
{
  other_fn *g = s->f;  // <- here
  return g != NULL;
}

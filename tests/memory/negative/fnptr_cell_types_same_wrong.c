// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_types_same.c
// Pins: record 0076 item 1: a value out of a member gives the member type's `ensures` and no more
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

int use(struct slot *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->f != NULL)
    CERASTES_ENSURES(r, cerastes_reads(*s))
{
  int r = s->f(1);
  CERASTES_CHECK(r > 0);  // <- here
  return r;
}

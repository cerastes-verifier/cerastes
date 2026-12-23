// expect: error function-type:precondition @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_store_impl.c
// Pins: record 0076 item 9: a member assignment of a function that does not meet the member's type
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int nat_fn(int x)
    CERASTES_REQUIRES(x >= 0);

static int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

struct slot {
  nat_fn *f;
};

int use(void)
{
  struct slot s;
  s.f = pos;  // <- here
  return s.f != NULL;
}

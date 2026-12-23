// expect: error null-dereference @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_bodiless_struct.c
// Pins: record 0076 item 8 (C4): under `owns` the declared-only function may store any value of the type: the member may be null after it
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

void fire(struct ops *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s));

static int handler(int x)
{
  return x;
}

int use(void)
{
  struct ops a = {handler};
  fire(&a);
  return a.cb(1) > 0;  // <- here
}

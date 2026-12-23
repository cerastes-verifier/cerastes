// expect: error null-dereference @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_nested.c
// Pins: record 0076 item 9: the nested member's call without the null fact
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

struct device {
  struct ops ops;
  int id;
};

int fire(struct device *d, int x)
    CERASTES_REQUIRES(cerastes_owns(*d))
    CERASTES_ENSURES(r, cerastes_owns(*d))
{
  return d->ops.cb(x);  // <- here
}

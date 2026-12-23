// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_zero_fill_empty.c
// Pins: record 0076 item 9: a member zeroed by `{}` is null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(int x)
{
  struct ops a = {};
  return a.cb(x + a.k);  // <- here
}

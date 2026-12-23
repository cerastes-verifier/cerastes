// expect: error null-dereference @ L24
// mode: c23
// c-only: as fnptr_cell_zero_fill.c
// twin: tests/memory/fnptr_cell_zero_fill.c
// Pins: record 0076 item 9: a member of an omitted nested structure is null: a call of it fails
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

struct outer {
  int n;
  struct ops in;
};

int use(int x)
{
  struct outer c = {1};
  return c.in.cb(x);  // <- here
}

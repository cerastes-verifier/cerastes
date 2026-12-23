// expect: error check @ L19
// mode: c23
// c-only: as fnptr_cell_zero_fill.c
// twin: tests/memory/fnptr_cell_zero_fill.c
// Pins: record 0076 item 9: an omitted member of a designated list is null, not unknown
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
  struct ops b = {.k = x};
  CERASTES_CHECK(b.cb != NULL);  // <- here
  return b.k;
}

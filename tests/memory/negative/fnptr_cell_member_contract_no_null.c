// expect: error null-dereference @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_contract.c
// Pins: record 0076 item 9: nothing is stated about a cell's value: without `s->cb != NULL` in the `requires` the call may be of null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int fire(struct ops *s, int x)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  return s->cb(x);  // <- here
}

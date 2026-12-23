// expect: error precondition @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_value.c
// Pins: record 0076 item 9: a zero-filled structure passed by value fails the callee's `s.cb != NULL` at the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

static int run(struct ops s)
    CERASTES_REQUIRES(s.cb != NULL)
{
  return s.cb(s.k);
}

int use(void)
{
  struct ops o = {0};
  return run(o);  // <- here
}

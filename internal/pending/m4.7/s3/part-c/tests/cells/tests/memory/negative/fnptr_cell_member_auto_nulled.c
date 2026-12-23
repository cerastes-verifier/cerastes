// expect: error null-dereference @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_auto.c
// Pins: record 0076 item 9: the member is assigned null before the call: the `fp != NULL` row at the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

int use(int x)
{
  struct ops a = {inc, 0};
  a.cb = NULL;
  return a.cb(x);  // <- here
}

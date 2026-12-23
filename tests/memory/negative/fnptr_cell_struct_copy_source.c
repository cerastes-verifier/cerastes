// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_struct_copy.c
// Pins: record 0076 item 9: the source after it was nulled is null though the copy is not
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
  struct ops b = a;
  a.cb = NULL;
  return b.k + a.cb(x);  // <- here
}

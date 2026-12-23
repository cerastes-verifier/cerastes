// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pointer_array.c
// Pins: C9.3: the member reached through an element of the array is the structure's cell: a null stored in the structure fails the call (UNSURE: as the positive)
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

int use(void)
{
  struct ops a = {inc, 0};
  struct ops b = {inc, 1};
  struct ops *t[2] = {&a, &b};
  b.cb = NULL;
  return t[1]->cb(t[0]->k) > 0;  // <- here
}

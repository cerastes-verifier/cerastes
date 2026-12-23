// expect: error uninitialized @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_uninit_member.c
// Pins: record 0076 item 9: the member is written on one branch only: its read is `uninitialized`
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

int use(bool flag)
{
  struct ops a;
  if (flag) {
    a.cb = inc;
  }
  a.k = 0;
  return a.cb != NULL;  // <- here
}

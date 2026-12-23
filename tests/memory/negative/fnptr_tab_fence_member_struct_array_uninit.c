// expect: error uninitialized @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_member_struct_array.c
// Pins: R12: a callback never written is read
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

struct table {
  struct ops ops[2];
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.ops[1].cb != NULL;  // <- here
}

// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_static_struct_array.c
// Pins: R12: a callback nothing set is called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int use(void)
{
  static struct ops t[2];
  return t[0].cb(1);  // <- here
}

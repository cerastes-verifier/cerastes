// expect: error null-dereference @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_global_struct_array.c
// Pins: R12: a callback nothing set is called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

static struct ops table[2];

int main(void)
{
  return table[0].cb(table[0].k);  // <- here
}

// expect: error uninitialized @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_member_array.c
// Pins: R12: an element never written is read
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct table {
  int (*f[2])(int);
  int n;
};

int use(void)
{
  struct table t;
  t.n = 0;
  return t.f[0] != NULL;  // <- here
}

// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_local_loop_reassigned_array.c
// Pins: F18 (iii-a): a `check` on a read through the reassigned pointer is proved, not assumed: here the element it reads is 0 in the first iteration
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the `check`
#include <cerastes.h>

int reassigned_then_checked(void)
{
  int a[3] = {1, 0, 3};
  int *pk = a;
  int i = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && last == i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    pk = &a[0];
    CERASTES_CHECK(pk[i + 1] > 0);  // <- here
    i++;
    last = i * pk[0];
  }
  return last;
}

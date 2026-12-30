// expect: error out-of-bounds @ L20
// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/ptr_local_loop_reassigned_array.c
// Pins: F18 (iii-a) and (iii-d): a read through the reassigned pointer outside the array is reported, and so is a false value of the read before the assignment
// Pre-registered (M4.8 session 2), before this file's first run: out-of-bounds at the read `pk[i + 1]`, then check at the false value (the second row was corrected after the first two runs: it began as permission for a dropped conjunct `pk == &a[0]`, which reports at four lines, not one)
#include <cerastes.h>

int reassigned_then_read(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && last == i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pk = &a[0];
    CERASTES_CHECK(pk[i + 1] > 0);  // <- here
    last = pk[i];
    i++;
  }
  return last;
}

int read_before_reassigned(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *pk = a;
  int i = 0;
  int last = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && last == i && pk == &a[0])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    CERASTES_CHECK(*pk == 2);  // <- here
    last = pk[i];
    pk = &a[0];
    i++;
  }
  return last;
}

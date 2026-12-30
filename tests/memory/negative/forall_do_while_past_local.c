// expect: error out-of-bounds @ L17
// mode: c23, c++20
// twin: tests/memory/forall_do_while.c
// Pins: record 0086 item 8 (c): a quantifier one past the end of a local array in the invariant of a `do ... while (0)`: the bound row
// Pre-registered from record 0086 (S19 Part B), written after its code and its mutation run (test-mutator-8), the lines read from the first run of the program on d1
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void f(void)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_INVARIANT(cerastes_forall(nonneg, a, 5))
  do {
  } while (0);
  (void)a[0];
}

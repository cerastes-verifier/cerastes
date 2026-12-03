// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_step_loop.c
// Pins: 0065 item 6: a wrong claim after a loop that walks a local array with a stepped pointer (r == n + 1, the loop returns n): the postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>

int walk_wrong(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == n + 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q++;
    i += 1;
  }
  return i;  // <- here
}

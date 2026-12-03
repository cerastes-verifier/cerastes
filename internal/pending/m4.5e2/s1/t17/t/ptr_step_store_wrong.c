// expect: error postcondition @ L16
// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/ptr_step_store.c
// Pins: 0065 item 6: a wrong claim after *p++ = v on a parameter under a range (p[1] == 9, it is 2) and after *q++ = *p++ over two local arrays (b[0] + b[1] is 3, not 4): each postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>

int fill_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[1] == 9 && r == 0)
{
  (void)n;
  *p++ = 1;
  *p++ = 2;
  return 0;  // <- here
}

int copy_wrong(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[2] = {1, 2};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  *q++ = *p++;
  *q++ = *p++;
  return b[0] + b[1];  // <- here
}

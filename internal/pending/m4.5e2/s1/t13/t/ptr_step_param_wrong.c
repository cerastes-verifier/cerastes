// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_step_param.c
// Pins: 0065 item 6: a wrong claim after p++ on a pointer parameter under owns_range (r == p[0], the cell read is p[1]): the postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>

int param_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  (void)n;
  p++;
  return *p;  // <- here
}

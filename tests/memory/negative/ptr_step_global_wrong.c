// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_step_global.c
// Pins: 0065 item 6: a wrong claim after gp++ on a global pointer (r == garr[0], the value is garr[1]): the postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>
#include <stddef.h>

static int garr[3] = {1, 2, 3};
static int *gp = NULL;

int global_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[0])
{
  gp = garr;
  gp++;
  return *gp;  // <- here
}

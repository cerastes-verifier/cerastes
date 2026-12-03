// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/ptr_step_element.c
// Pins: 0065 item 6: a wrong claim after ps[1]++ on an element of an array of pointers: the postcondition fails at the return
// Pre-registered from record 0065 item 6 (Part B; the wrong-value functions are those of ptr_step_value_wrong.c, split per positive for the harness's twin rule), before any run on the joined build
#include <cerastes.h>
#include <stddef.h>

int element_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a;
  ps[1]++;
  return *ps[1];  // <- here
}

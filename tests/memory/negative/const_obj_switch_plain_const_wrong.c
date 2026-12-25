// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_switch_plain_const.c
// Pins: a `const` scalar that is no cell keeps its value in a `switch` body
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  int r = 0;
  switch (1) {
  case 1:;
    const int k = 4;
    r = k;
    break;
  }
  CERASTES_CHECK(r == 5);  // <- here
  return r;
}

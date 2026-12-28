// expect: error check @ L13
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0041 item 3, the control of audit P's programs: an external pointer global that holds `&g` makes `g` unknown
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
#include <cerastes.h>

static int g = 5;
int *gd = &g;

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5;
}

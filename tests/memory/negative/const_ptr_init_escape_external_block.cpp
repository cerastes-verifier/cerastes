// expect: error check @ L18
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0041 item 3, the control of audit P's programs: an external `const` structure that holds `&g` makes `g` unknown
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
extern const H ch = {&g, 1};

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5;
}

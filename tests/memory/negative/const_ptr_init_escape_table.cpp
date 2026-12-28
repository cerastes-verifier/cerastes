// expect: error check @ L14
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0078 item 11 (b) with record 0041 item 3: another file's initializer reaches `g` through a pointer cell of a `static const` block that an external pointer global holds (a table of pointers): `g` is unknown in `main`
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
#include <cerastes.h>

static int g = 5;
static int *const tab[1] = {&g};
int *const *gt = tab;

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5;
}

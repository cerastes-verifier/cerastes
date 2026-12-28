// expect: error check @ L14
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0078 item 11 (a): an external `const` pointer to a `static const` block gives the block away, so another file reaches `g` through its pointer cell (a table of pointers)
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
#include <cerastes.h>

static int g = 5;
static int *const tab[1] = {&g};
extern int *const *const pt = tab;

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5;
}

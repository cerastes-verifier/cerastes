// expect: error check @ L21
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0078 item 11 (a): an external `const` pointer to a `static const` block gives the block away, so another file reaches `g` through its pointer cell, also where the pointer is read in `main`
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
// Corrected after the first run of the built code: `(void)n;` against the front end's warning
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
static const H ch = {&g, 1};
extern const H *const ph = &ch;

int main()
{
  int n = ph->n;
  CERASTES_CHECK(g == 5 && n == 1);  // <- here
  return g - 5 + n - 1;
}

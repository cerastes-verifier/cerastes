// expect: error check @ L20
// mode: c++20
// twin: tests/memory/const_ptr_init_escape_block.cpp
// Pins: record 0078 item 11 (b) with record 0041 item 3: another file's initializer reaches `g` through a pointer cell of a `static const` block that a `static` pointer global holds whose own address is an external pointer's initial value: `g` is unknown
// Pre-registered from record 0078 item 11 ("But what `K` points to does not") and audit P's program, before this file's first run
#include <cerastes.h>

struct H {
  int *m;
  int n;
};

static int g = 5;
static const H ch = {&g, 1};
static const H *gh = &ch;
const H **gpp = &gh;

int main()
{
  CERASTES_CHECK(g == 5);  // <- here
  return g - 5;
}

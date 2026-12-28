// expect: error check @ L18
// mode: c++20
// twin: tests/memory/const_mem_global.c
// Pins: C++: an external object's values stay unknown, its `const` member too
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct item g = {1, 2};

int main(void)
{
  CERASTES_CHECK(g.id == 1);  // <- here
  return 0;
}

// expect: rejected cerastes-unsupported_declaration @ L15
// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_global.c
// Pins: a global array of such structures (question 1546)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};  // <- here

int f(void)
{
  return g[0].id;
}

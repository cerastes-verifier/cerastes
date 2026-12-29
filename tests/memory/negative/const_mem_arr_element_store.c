// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ranges.c
// Pins: a callee under `owns(p[i])` writes the element's `id` through a cast
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

void f(struct item *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(p[i]))
    CERASTES_ENSURES(cerastes_owns(p[i]))
{
  *(int *)&p[i].id = 9;  // <- here
}

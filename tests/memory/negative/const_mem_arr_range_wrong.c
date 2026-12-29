// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ranges.c
// Pins: a range callee writes `count` and claims the old value
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && p[1].count == cerastes_old(p[1].count))
{
  p[1].count = 1;
}  // <- here

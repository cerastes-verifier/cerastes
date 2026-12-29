// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_decl_owns_range.c
// Pins: a store through a cast into the `id` of an element under `cerastes_owns_range`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  *(int *)&p[1].id = 9;  // <- here
}

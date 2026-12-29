// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_ranges.c
// Pins: a callee under `owns_range` lets another keep an element: its `ensures` cannot be given back
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  keep(&p[1]);
}  // <- here

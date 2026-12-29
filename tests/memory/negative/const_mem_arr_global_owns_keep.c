// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: a function that holds `owns(g)` lets a callee keep a share of an element: the `return` cannot give the object back
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  keep(&g[1]);
}  // <- here

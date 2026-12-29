// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_return_row.c
// Pins: a callee under `owns(*p)` that lets another function keep a share cannot give the object back: the row at the `return`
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
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  keep(p);
}

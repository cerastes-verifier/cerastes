// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_cover_not_escaped.c
// Pins: record 0076 item 8: a wrong value of the covered structure is reported
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

static struct buf* where(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;
  fire();
  return &s;
}

int main(void)
{
  struct buf* p = where();
  p->n = 1;
  fire();
  CERASTES_CHECK(p->n == 2);  // <- here
  return 0;
}

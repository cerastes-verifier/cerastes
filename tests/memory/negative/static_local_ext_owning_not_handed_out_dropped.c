// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_not_handed_out.c
// Pins: record 0076 item 8: the block under the uncovered output is the caller's: not freed, it is reported
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct buf* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(void)
{
  static struct buf s;
  struct buf* p = get();
  if (p != NULL)
  {
    CERASTES_CHECK(p != &s);
  }
  return s.n > 0;
}  // <- here

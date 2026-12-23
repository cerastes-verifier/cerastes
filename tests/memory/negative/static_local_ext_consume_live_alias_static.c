// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_consume_live_alias.c
// Pins: record 0076 item 8: the object may be the handed-out `spare`, so it cannot be given for good, even where the live pointer `p` pays for the liveness the call lends and `abort` ends the path before any later row
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct obj
{
  int v;
};

void obj_delete(struct obj* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj spare;
  return &spare;
}

void use(struct obj* p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  struct obj* q = where();
  if (p == q)
  {
    obj_delete(q);  // <- here
    abort();
  }
}

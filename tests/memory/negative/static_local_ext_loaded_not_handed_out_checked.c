// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/static_local_ext_loaded_not_handed_out.c
// Pins: record 0076 item 8: the declared-only function carries `s`'s atom, so the member set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(int x)
{
  static struct obj s;
  s.k = x;
  struct obj** pp = get();
  (*pp)->k = 1;
  CERASTES_CHECK(s.k == x);  // <- here
  return s.k < 0;
}

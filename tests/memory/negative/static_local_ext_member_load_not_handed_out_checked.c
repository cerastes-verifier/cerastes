// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/static_local_ext_member_load_not_handed_out.c
// Pins: record 0076 item 8: the declared-only functions carry `s`'s atom, so the value set before their calls is unknown after them
#include <cerastes.h>
#include <stddef.h>

struct buf
{
  int n;
  int m;
};

struct outer
{
  struct buf in;
  int k;
};

struct holder
{
  struct outer* b;
};

struct holder* get_held(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && r->b != NULL && cerastes_owns(*r->b));

int use(int x)
{
  static struct outer s;
  s.k = x;
  struct holder* h = get_held();
  h->b->k = 1;
  CERASTES_CHECK(s.k == x);  // <- here
  return s.k < 0;
}

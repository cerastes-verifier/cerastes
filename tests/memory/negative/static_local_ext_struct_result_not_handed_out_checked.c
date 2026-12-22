// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_struct_result_not_handed_out.c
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

struct pair
{
  int* p;
  int tag;
};

struct pair get_pair(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int use(int x)
{
  static struct outer s;
  s.k = x;
  struct pair c = get_pair();
  *c.p = 1;
  CERASTES_CHECK(s.k == x);  // <- here
  return s.k < 0;
}

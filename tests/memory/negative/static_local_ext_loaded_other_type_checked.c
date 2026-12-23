// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_loaded_other_type.c
// Pins: record 0076 item 8: the value written through the loaded place is the one read back after a call that changes the handed-out local
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

struct other
{
  long v;
};

struct other** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

struct obj* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct obj s;
  return &s;
}

int use(void)
{
  struct other** pp = get();
  (*pp)->v = 1;
  struct obj* q = where();
  q->k = 2;
  CERASTES_CHECK((*pp)->v == 2);  // <- here
  return 0;
}

// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/static_local_ext_loaded_other_type_handed_out.c
// Pins: record 0076 item 8: a wrong value of the member read through the loaded place is reported
#include <cerastes.h>
#include <stddef.h>

struct obj
{
  int k;
  int m;
};

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;
  return &n;
}

struct obj** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(void)
{
  struct obj** pp = get();
  (*pp)->k = 1;
  int* q = where();
  *q = 2;
  CERASTES_CHECK((*pp)->k == 2);  // <- here
  return 0;
}

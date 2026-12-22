// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_struct_result_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): a returned structure holds the pointer to an object of the handed-out `n`'s type: the cover does not reach through the structure
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  int* p;
  int tag;
};

struct pair get_pair(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  struct pair a = get_pair();
  *a.p = 1;
  int* q = where();
  *q = 2;
  CERASTES_CHECK(*a.p == 1);
  return 0;
}

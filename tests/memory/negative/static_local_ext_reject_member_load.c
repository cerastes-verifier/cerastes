// expect: rejected cerastes-unsupported_declaration @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_member_load_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): an object of the type of the handed-out `s` reached through a member of the result (`owns(*r->b)`)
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

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;  // <- here
  return &s;
}

int use(void)
{
  struct holder* h = get_held();
  struct outer* a = h->b;
  a->k = 1;
  struct outer* q = where();
  q->k = 2;
  CERASTES_CHECK(a->k == 1);
  return 0;
}

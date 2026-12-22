// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_other_outputs_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): a `live` output of the type of a member of the handed-out `s`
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

struct buf* get_live(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;  // <- here
  return &s;
}

int use(void)
{
  struct buf* a = get_live();
  struct outer* q = where();
  CERASTES_CHECK(a != &q->in);
  return a == NULL || q == NULL;
}

// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): `where` hands `s` out and the declared-only function returns a structure of the type of `s.in`: another unit may return `&where()->in`, which the cover cannot say (Audit X, W1)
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

struct buf* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;  // <- here
  return &s;
}

int use(void)
{
  struct buf* a = get();
  a->n = 1;
  struct outer* q = where();
  q->in.n = 2;
  CERASTES_CHECK(a->n == 1);
  return 0;
}

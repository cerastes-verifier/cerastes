// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_leaf.c
// Pins: record 0076 item 8: the result of the declared-only function may be `&s.in.n` of the handed-out `s`, so the write through `q` may change it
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

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  struct outer* q = where();
  q->in.n = 2;
  CERASTES_CHECK(*a == 1);  // <- here
  return 0;
}

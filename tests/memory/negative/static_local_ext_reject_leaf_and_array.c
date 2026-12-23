// expect: rejected cerastes-unsupported_declaration @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_nested_leaf.c
// Pins: record 0076 item 8 (C) (M8): an `int` array member beside the `int` leaves: the cover cannot list every `int` sub-object, so the local is refused although some are leaves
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
  int arr[2];
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct outer* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct outer s;  // <- here
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  struct outer* q = where();
  q->in.n = 2;
  CERASTES_CHECK(q->in.n == 2);
  return 0;
}

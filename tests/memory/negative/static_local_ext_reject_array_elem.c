// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_array_elem_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): `where` hands `s` out and the declared-only function returns an `int*`, which may be `&where()->arr[1]`: the cover lists no array element (Audit X, W1)
#include <cerastes.h>
#include <stddef.h>

struct wrap
{
  int arr[4];
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct wrap* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct wrap s;  // <- here
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  struct wrap* q = where();
  q->arr[1] = 2;
  CERASTES_CHECK(*a == 1);
  return 0;
}

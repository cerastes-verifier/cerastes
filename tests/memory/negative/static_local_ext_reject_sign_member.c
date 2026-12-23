// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the handed-out structure has `int` leaves and the declared-only function returns an `unsigned*`, which may be `&where()->k`: the cover goes by exact types and lists no leaf for it
#include <cerastes.h>
#include <stddef.h>

struct st
{
  int k;
  int m;
};

unsigned* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;  // <- here
  return &s;
}

int use(void)
{
  struct st* q = where();
  unsigned* a = get();
  *a = 1u;
  q->k = 0;
  CERASTES_CHECK(*a == 1u);
  return 0;
}

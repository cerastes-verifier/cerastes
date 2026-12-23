// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the handed-out structure has an `enum` leaf beside its `int` leaf: the declared-only `int*` may be `&where()->c`, and the cover lists `k` only
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

struct st
{
  enum color c;
  int k;
};

int* get(void)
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
  int* a = get();
  *a = 1;
  q->c = RED;
  CERASTES_CHECK(*a == 1);
  return 0;
}

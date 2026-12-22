// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_pointer.c
// Pins: record 0076 item 8 (C) (M8): the other direction: the handed-out local is an `int` and the declared-only function returns an `enum color*`, which may be `&n` (`int*` converts to `enum color*` in C without a cast)
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

enum color* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  enum color* a = get();
  *a = GREEN;
  int* q = where();
  *q = 0;
  CERASTES_CHECK(*a == GREEN);
  return 0;
}

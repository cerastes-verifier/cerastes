// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the handed-out `c` has an enumeration type and the declared-only function returns an `int*`: an `enum color*` converts to `int*` in C without a cast, so it may be `&c`, which the cover never lists
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;  // <- here
  return &c;
}

int use(void)
{
  int* a = get();
  *a = 1;
  enum color* q = where();
  *q = RED;
  CERASTES_CHECK(*a == 1);
  return 0;
}

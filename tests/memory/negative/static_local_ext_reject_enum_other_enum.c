// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_plain.c
// Pins: record 0076 item 8 (C) (M8): two different enumerations of one width are read as one type: an `enum color*` converts to `int*` and from there to `enum shade*` without a cast, so the result may be `&c`
#include <cerastes.h>
#include <stddef.h>

enum color
{
  RED,
  GREEN
};

enum shade
{
  DARK,
  LIGHT
};

enum shade* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;  // <- here
  return &c;
}

int use(void)
{
  enum shade* a = get();
  *a = LIGHT;
  enum color* q = where();
  *q = RED;
  CERASTES_CHECK(*a == LIGHT);
  return 0;
}

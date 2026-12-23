// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/static_local_ext_leaf_kinds_enum.c
// Pins: record 0076 item 8: the result of the declared-only function may be the enumeration member of the handed-out `s`, so the write through `q` may change it
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

enum color
{
  RED,
  GREEN,
  BLUE
};

struct st
{
  enum color c;
  bool b;
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct st* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct st s;
  return &s;
}

int use_color(void)
{
  enum color* a = get_color();
  *a = GREEN;
  struct st* q = where();
  q->c = BLUE;
  CERASTES_CHECK(*a == GREEN);  // <- here
  return *a == RED;
}

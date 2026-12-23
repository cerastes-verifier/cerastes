// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out.c
// Pins: record 0076 item 8: the declared-only function carries `s`'s atom, so the `enum` member set before its call is unknown after it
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

int* get_int(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int** get_loaded(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int use(void)
{
  static struct st s;
  s.c = GREEN;
  int* a = get_int();
  CERASTES_CHECK(s.c == GREEN);  // <- here
  return *a < 0 || s.c == RED;
}

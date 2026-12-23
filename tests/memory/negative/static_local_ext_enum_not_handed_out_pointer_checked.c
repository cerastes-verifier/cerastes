// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_enum_not_handed_out_pointer.c
// Pins: record 0076 item 8: the declared-only function carries `n`'s atom, so the value set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

enum color : int
{
  RED,
  GREEN
};

enum color* get_color(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int** get_ind(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(void)
{
  static int n;
  static enum color* p;
  n = 1;
  enum color* e = get_color();
  CERASTES_CHECK(n == 1);  // <- here
  p = NULL;
  return *e == RED || p == NULL || n < 0;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands `s` out, so its `enum` leaf beside a declared-only `int*`, direct or through a load, refuses nothing, and no result is a member of `s`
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
  int* a = get_int();
  int** pp = get_loaded();
  s.c = GREEN;
  *a = 0;
  **pp = 0;
  CERASTES_CHECK(s.c == GREEN);
  return s.c == RED;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): an enumeration and an integer type of another width stay two types, so a handed-out `short` enumeration beside a declared-only `int*` is accepted
#include <cerastes.h>
#include <stddef.h>

enum color : short
{
  RED,
  GREEN
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

enum color* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color c;
  return &c;
}

int use(void)
{
  int* a = get();
  *a = 1;
  enum color* q = where();
  *q = GREEN;
  CERASTES_CHECK(*a == 1);
  CERASTES_CHECK(*q == GREEN);
  return *a < 0;
}

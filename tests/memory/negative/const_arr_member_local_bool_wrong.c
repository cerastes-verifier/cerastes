// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_bool.c
// Pins: a wrong value of an element of a `bool` array member of a frozen structure
#include <cerastes.h>

struct B {
  bool b[2];
};

int local(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct B m = {{true, false}};
  return m.b[0];  // <- here
}

int param(const struct B m)
{
  return m.b[0];
}

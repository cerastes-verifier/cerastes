// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_enum.c
// Pins: a comparison with an element of an enumeration array member of a frozen structure claimed to fail
#include <cerastes.h>

enum E { X, Y };

struct S {
  enum E e[2];
};

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct S m = {{X, Y}};
  return m.e[0] == X;  // <- here
}

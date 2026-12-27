// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_member_local_pointer.c
// Pins: a null pointer member of a frozen structure claimed not to be null
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p[2];
};

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct S m = {{NULL, NULL}};
  return m.p[0] == NULL;  // <- here
}

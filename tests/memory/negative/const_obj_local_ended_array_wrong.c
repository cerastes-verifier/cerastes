// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_obj_local_ended.c
// Pins: record 0078 item 2: the exit of a frozen array gives its const share up: a read through a pointer after the block has ended is a permission error
#include <cerastes.h>

int f(void)
{
  int r = 0;
  const int *p = &r;
  {
    const int a[2] = {4, 5};
    p = a;
    r = *p;
  }

  return *p;  // <- here
}

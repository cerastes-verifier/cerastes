// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_obj_local_ended.c
// Pins: record 0078 item 2: the exit of a frozen structure gives the const share of each leaf up: a read through a pointer to a member after the block has ended is a permission error
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int f(void)
{
  int r = 0;
  const int *p = &r;
  {
    const struct P s = {4, 5};
    p = &s.y;
    r = *p;
  }

  return *p;  // <- here
}

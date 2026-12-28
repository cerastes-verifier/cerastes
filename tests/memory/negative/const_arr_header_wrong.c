// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_arr_header.c
// Pins: a wrong member of an element of a header's table claimed
// Pre-registered from record 0078 item 7 (Part A), before any run
#include "../headers/const_arr_header.h"

int measure(void)
{
  return 5;
}

int main(void)
{
  int r = measure();
  (void)r;
  int v = htab[1].lo;
  CERASTES_CHECK(v == 4);  // <- here
  return v;
}

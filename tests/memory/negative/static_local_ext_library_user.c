// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_library.c
// Pins: record 0076 item 8: a declared-only function of the program beside `malloc` and `free` does take it
#include <cerastes.h>
#include <stdlib.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  int* p = (int*)malloc(sizeof(int));
  free(p);
  fire();
  CERASTES_CHECK(n == x);  // <- here
  return n;
}

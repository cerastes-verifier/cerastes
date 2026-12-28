// expect: error check @ L17
// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_typedef.c
// Pins: a wrong element of an array reached through a typedef and one through `__typeof__`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef const int T3[3];

static T3 K = {1, 2, 3};
static const __typeof__(K) M = {7, 8};

static int first(void)
{
  CERASTES_CHECK(K[2] == 2);  // <- here
  return K[2];
}

int main(void)
{
  CERASTES_CHECK(M[2] == 8);  // <- here
  return first() + (M[0] - 7);
}

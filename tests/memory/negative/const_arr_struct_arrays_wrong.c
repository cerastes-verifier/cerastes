// expect: error postcondition @ L21
// expect: error postcondition @ L27
// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_arrays.c
// Pins: a wrong value of an array member of an element: an `int` element, a zero-filled one and a `char` one
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct row {
  int w[2];
  char tag[3];
};

static const struct row T[2] = {{{10, 20}, {97, 98}}, {{30}, {99}}};

int listed(void)
    CERASTES_ENSURES(r, r == 10)
{
  return T[0].w[1];  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 30)
{
  return T[1].w[1];  // <- here
}

int tag(void)
    CERASTES_ENSURES(r, r == 97)
{
  return T[1].tag[0];  // <- here
}

int main(void)
{
  return 0;
}

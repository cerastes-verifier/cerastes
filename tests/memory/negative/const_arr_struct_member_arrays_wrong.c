// expect: error postcondition @ L25
// expect: error check @ L30
// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_member_arrays.c
// Pins: a wrong `bool`, enumeration and pointer element of an array member of an element structure
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

struct rec {
  bool on[2];
  enum color c[2];
  int *p[2];
};

static int x = 3;
static const struct rec T[2] = {{{true, false}, {BLUE}, {&x}}, {{false, true}, {GREEN, BLUE}, {&x, &x}}};

int flag(void)
    CERASTES_ENSURES(r, r == 0)
{
  return T[1].on[1] ? 1 : 0;  // <- here
}

static int hue(void)
{
  CERASTES_CHECK(T[0].c[1] == BLUE);  // <- here
  return 0;
}

int main(void)
{
  CERASTES_CHECK(T[0].p[1] == &x);  // <- here
  return hue();
}

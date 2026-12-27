// expect: error postcondition @ L25
// expect: error postcondition @ L31
// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/const_arr_member_scalars.c
// Pins: a wrong `bool`, enumeration and typedef'd array member element
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };
typedef int A2[2];

struct cfg {
  bool on[3];
  enum color c[2];
  A2 lim;
};

static const struct cfg G = {{true, false, true}, {BLUE}, {7, 8}};

int flag(void)
    CERASTES_ENSURES(r, r == 1)
{
  return G.on[1] ? 1 : 0;  // <- here
}

int hue(void)
    CERASTES_ENSURES(r, r == 1)
{
  return G.c[1] == BLUE;  // <- here
}

int main(void)
{
  CERASTES_CHECK(G.lim[1] == 7);  // <- here
  return 0;
}

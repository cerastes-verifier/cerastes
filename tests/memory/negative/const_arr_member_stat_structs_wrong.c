// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_arr_member_stat_structs.c
// Pins: a wrong value of a member of an array of structures in a `static const` structure
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

struct pair {
  struct point p[2];
};

static const struct pair G = {{{1, 2}, {3, 4}}};

int main(void)
{
  CERASTES_CHECK(G.p[1].x == 2);  // <- here
  return G.p[1].x;
}

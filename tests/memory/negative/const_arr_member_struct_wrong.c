// expect: error postcondition @ L25
// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/const_arr_member_struct.c
// Pins: a wrong leaf of a member array of structures, the last element's and in a copy
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  struct item it[2];
  int n;
};

static const struct box B = {{{1, 2}, {3, 4}}, 5};

int last(void)
    CERASTES_ENSURES(r, r == 3)
{
  return B.it[1].y;  // <- here
}

int main(void)
{
  struct item t = B.it[0];
  CERASTES_CHECK(t.y == 1);  // <- here
  return t.x;
}

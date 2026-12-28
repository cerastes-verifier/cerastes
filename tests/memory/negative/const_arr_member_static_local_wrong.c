// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_member_static_local.c
// Pins: the sum over a member array of structures of a `static const` local claimed wrong
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  bool on[2];
  struct item it[2];
};

int sum(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const struct box B = {{true, false}, {{1, 2}, {3, 4}}};
  return B.it[0].x + B.it[1].x;  // <- here
}

int main(void)
{
  return 0;
}

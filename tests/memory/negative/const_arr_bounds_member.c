// expect: error out-of-bounds @ L27
// expect: error out-of-bounds @ L33
// expect: error out-of-bounds @ L39
// mode: c23, c++20
// twin: tests/memory/const_arr_member_struct.c
// Pins: an index out of range in array members: a member array of structures, a matrix member and a `bool` member
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  struct item it[2];
  int g[2][2];
  bool on[2];
};

static const struct box B = {{{1, 2}, {3, 4}}, {{5, 6}}, {true}};

int element(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  return B.it[i].y;  // <- here
}

int cell(int j)
    CERASTES_REQUIRES(0 <= j && j <= 2)
{
  return B.g[1][j];  // <- here
}

int flag(int i)
    CERASTES_REQUIRES(0 <= i && i <= 2)
{
  return B.on[i] ? 1 : 0;  // <- here
}

int main(void)
{
  return 0;
}

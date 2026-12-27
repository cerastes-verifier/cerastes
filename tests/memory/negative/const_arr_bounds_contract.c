// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_table.c
// Pins: a contract that reads a `static const` array of structures at an index its own bound lets reach one past the end
#include <cerastes.h>
#include <stddef.h>

struct entry {
  int code;
  int cost;
};

static const struct entry TABLE[4] = {{2, 20}, {3, 35}, {5, 10}, {8, 80}};

int find(int code)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r <= 4 && TABLE[r].code == code))  // <- here
{
  int first = TABLE[0].code;
  return code - code + first - first - 1;
}

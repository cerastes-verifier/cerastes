// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/const_arr_table.c
// Pins: the lookup table's contract naming the found entry's cost
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct entry {
  int code;
  int cost;
};

static const struct entry TABLE[4] = {{2, 20}, {3, 35}, {5, 10}, {8, 80}};

int find(int code)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r < 4 && TABLE[r].cost == code))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (TABLE[i].code == code) {
      return i;  // <- here
    }
    i = i + 1;
  }
  return -1;
}

int main(void)
{
  return 0;
}

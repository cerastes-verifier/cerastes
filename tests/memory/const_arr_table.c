// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a lookup table as a user writes it: `static const` structure rows searched in a loop, the contract naming the found index's entry
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct entry {
  int code;
  int cost;
};

static const struct entry TABLE[4] = {{2, 20}, {3, 35}, {5, 10}, {8, 80}};

int find(int code)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r < 4 && TABLE[r].code == code))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (TABLE[i].code == code) {
      return i;
    }
    i = i + 1;
  }
  return -1;
}

int main(void)
{
  int r = find(5);
  if (r >= 0) {
    int c = TABLE[r].code;
    CERASTES_CHECK(c == 5);
    return c - c;
  }
  CERASTES_CHECK(TABLE[2].cost == 10 && TABLE[3].code == 8 && TABLE[3].cost == 80);
  return 0;
}

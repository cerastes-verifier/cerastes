// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a frozen array of structures lent twice, then read in a loop that writes a mutable local through a pointer
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  int a = get(&t[0].x);
  int b = get(&t[0].x);
  int s = 0;
  int *p = &s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && p == &s && s == (i == 0 ? 0 : i == 1 ? 2 : 6) && t[0].y == 2 && t[1].y == 4 && t[1].x == 3)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *p = *p + t[i].y;
    i = i + 1;
  }
  CERASTES_CHECK(a == 1 && b == 1 && s == 6 && t[1].x == 3);
  return (a - 1) + (b - 1) + (s - 6);
}

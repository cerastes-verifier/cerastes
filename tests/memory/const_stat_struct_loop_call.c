// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose body lends a member's address to a `reads` parameter and calls a holder: the loop holds the block's whole share
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int one(void)
    CERASTES_ENSURES(r, r == 3)
{
  return P.x;
}

int main(void)
{
  const int *y = &P.y;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && s == 7 * i)
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    s += one() + get(y);
    i++;
  }
  CERASTES_CHECK(s == 35 && *y == 4);
  return s - 35;
}

// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_loop_call.c
// Pins: a store into a member inside a holder's loop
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
    int *w = (int *)&P.y;
    *w = 4;  // <- here
    i++;
  }
  CERASTES_CHECK(s == 35 && *y == 4);
  return s - 35;
}

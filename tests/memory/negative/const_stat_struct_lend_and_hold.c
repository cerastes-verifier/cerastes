// expect: error permission @ L61
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_blocks.c
// Pins: M8 (record 0075 item 11): the address of a block is passed to a function that reads that block by name: cerastes cannot lend and hold one `const` object in a call
// Measured in the first run of the blocks (it is the rule of a `const` array, not a prediction of this part)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

struct mut {
  int k;
};

static const struct point A = {1, 2};
static const struct point B = {3, 4};
static const struct point C = {5, 6};
static const int K[2] = {7, 8};
static const int L = 9;
static struct mut M = {10};

int both(const struct point *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + C.x)
{
  return p->x + C.x;
}

int two(void)
    CERASTES_ENSURES(r, r == 6)
{
  return A.y + B.y;
}

int three(void)
    CERASTES_ENSURES(r, r == 9 + 8 + 9)
{
  const int *l = &L;
  return A.x + B.x + C.x + K[1] + *l;
}

int looped(void)
    CERASTES_ENSURES(r, r == 36)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s == 12 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += A.x + B.x + C.y + A.y;
    i++;
  }
  return s;
}

int main(void)
{
  int a = both(&C);  // <- here
  int b = both(&B);
  int c = two();
  int d = three();
  int e = looped();
  CERASTES_CHECK(a == 6 && b == 8 && c == 6 && d == 26 && e == 36 && M.k == 10);
  return (a - 6) + (b - 8) + (c - 6) + (d - 26) + (e - 36) + (M.k - 10);
}

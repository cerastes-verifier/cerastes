// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: records 0078 item 7 and 0082: a function that holds a `const` table and has a quantified precondition over a mutable range: the range's elements and the table's entry are read in one body
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 50}};

static int both(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 3)
{
  (void)n;
  int a = p[1].x;
  return a <= p[1].y ? T[1].x : 3;
}

int main(void)
{
  struct P m[3] = {{0, 0}, {0, 0}, {0, 0}};
  int r = both(m, 3);
  CERASTES_CHECK(r == 3);
  return r - 3;
}

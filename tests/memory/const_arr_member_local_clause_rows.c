// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2's clause shape for a frozen local structure's array member of rows: every cell's value is kept, the last one's too, and a cell is lent for reading
// Pre-registered from record 0078 item 2 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct W {
  int t[2][3];
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int use(void)
    CERASTES_ENSURES(r, r == 6)
{
  const struct W w = {{{1, 2, 3}, {4, 5, 6}}};
  int v = get(&w.t[1][2]);
  CERASTES_CHECK(v == 6 && w.t[0][0] == 1);
  return v;
}

int main(void)
{
  return use() - 6;
}

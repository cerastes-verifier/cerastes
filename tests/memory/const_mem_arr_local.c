// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: local arrays by list, partial list and `{}`: `id` read, `count` written, an element lent by address
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static int sum(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->id < 100 && p->count < 100 && p->id >= 0 && p->count >= 0)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id + p->count)
{
  return p->id + p->count;
}

static int listed(void)
    CERASTES_ENSURES(r, r == 8)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  a[1].count = 5;
  int s = sum(&a[1]);
  CERASTES_CHECK(s == 8 && a[0].id == 1 && a[1].id == 3);
  return s;
}

static int partial(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct item a[3] = {{1, 2}};
  CERASTES_CHECK(a[1].id == 0 && a[2].count == 0);
  return a[0].id;
}

static int zeroed(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct item a[2] = {};
  a[0].count = 7;
  CERASTES_CHECK(a[1].id == 0 && a[0].count == 7);
  return a[0].count;
}

int main(void)
{
  int x = listed();
  int y = partial();
  int z = zeroed();
  CERASTES_CHECK(x == 8 && y == 1 && z == 7);
  return (x == 8 && y == 1 && z == 7) ? 0 : 1;
}

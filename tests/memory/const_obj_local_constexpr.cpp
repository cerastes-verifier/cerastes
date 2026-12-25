// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 items 1 and 2: a `constexpr` scalar whose address is taken, a `constexpr` array and a `constexpr` structure are frozen as `const` ones are (C++ only: the pinned front end does not parse C23's `constexpr`)
// Pre-registered from record 0078 item 2 (Part L), before any run: verified (C++20)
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

static int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  (void)n;
  return a[0];
}

static int sum_of(const P *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100 && 0 <= p->y && p->y <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + p->y)
{
  return p->x + p->y;
}

int use(void)
    CERASTES_ENSURES(r, r == 21)
{
  constexpr int k = 7;
  constexpr int a[3] = {3, 2, 1};
  constexpr P s = {5, 6};
  int u = get(&k);
  int v = first(a, 3);
  int w = sum_of(&s);
  CERASTES_CHECK(k == 7 && a[2] == 1);
  return u + v + w;
}

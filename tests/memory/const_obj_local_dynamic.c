// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 (table T-I): the freeze follows the LAST statement the initializer makes: a call, arithmetic, `?:`, two declarators where the second reads the first through its address, an array element that is a call, a list that mixes constants and calls, and elements computed from a parameter (each array in a function of its own: one function with all of them takes minutes)
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

static int seven(void)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int bump(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p + 1)
{
  return *p + 1;
}

static int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  (void)n;
  return a[0];
}

int scalars(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x + 9 + (x > 5 ? x : 0))
{
  const int k = seven();
  const int m = x + 1;
  const int c = x > 5 ? x : 0;
  const int u = 1, v = bump(&u);
  int s = get(&k) + get(&m) + get(&c);
  CERASTES_CHECK(u == 1);
  return s + get(&v) - 1;
}

int call_element(void)
    CERASTES_ENSURES(r, r == 7)
{
  const int a[2] = {seven(), 2};
  CERASTES_CHECK(a[1] == 2);
  return first(a, 2);
}

int mixed_list(void)
    CERASTES_ENSURES(r, r == 1)
{
  const int b[3] = {1, seven(), 3};
  CERASTES_CHECK(b[1] == 7 && b[2] == 3);
  return b[0];
}

int computed(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x)
{
  const int d[2] = {x, x + 2};
  CERASTES_CHECK(d[1] == x + 2);
  return d[0];
}

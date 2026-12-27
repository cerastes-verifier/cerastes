// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a frozen scalar, array and structure declared DIRECTLY in a `switch` body, in the last section: with and without a `default`, with a value that matches no label, with a `break` before the declaration (out of the body and out of a braced block that holds its own frozen local), between two declarations, and left by the closing brace
// Pre-registered from record 0078 item 2 (Part L), before any run: verified
#include <cerastes.h>
#include <stddef.h>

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

struct P {
  int x;
  int y;
};

static int get_x(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x)
{
  return p->x;
}

int no_default(int n)
    CERASTES_ENSURES(r, (n == 1 && r == 10) || (n != 1 && r == 0))
{
  int r = 0;
  switch (n) {
  case 1:;
    const int k = 4;
    const int a[2] = {1, 2};
    const struct P p = {5, 6};
    r = get(&k) + first(a, 2) + get_x(&p);
    break;
  }
  return r;
}

int with_default(int n)
    CERASTES_ENSURES(r, (n == 0 && r == 0) || (n != 0 && r == 5))
{
  int r = 0;
  switch (n) {
  case 0:
    break;
  default:;
    const int k = 4;
    const int a[2] = {1, 2};
    r = get(&k) + first(a, 2);
    break;
  }
  return r;
}

int falls_out(int n)
    CERASTES_ENSURES(r, r == 0 || r == 4)
{
  int r = 0;
  switch (n) {
  case 2:;
    const int k = 4;
    r = get(&k);
  }
  return r;
}

int break_before(int n, int m)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  int r = 0;
  switch (n) {
  case 1:;
    {
      const int j = 1;
      if (get(&j) == m) {
        break;
      }
    }
    if (m == 2) {
      break;
    }
    const int k = 1;
    const int a[2] = {2, 3};
    r = get(&k) + first(a, 2);
    break;
  }
  return r;
}

int break_between(int n, int m)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  int r = 0;
  switch (n) {
  case 1:;
    const int k = 1;
    if (get(&k) == m) {
      break;
    }
    const int a[2] = {2, 3};
    r = get(&k) + first(a, 2);
    break;
  }
  return r;
}

int use(void)
    CERASTES_ENSURES(r, r == 15)
{
  int a = no_default(1) + no_default(7);
  int b = with_default(9) + with_default(0);
  return a + b;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: a frozen scalar and a frozen array inside the braces of a `case` section, with a `break` before the declaration, and a `switch` without a `default`
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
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

int braces(int n)
    CERASTES_ENSURES(r, r == 0 || r == 8)
{
  int r = 0;
  switch (n) {
  case 0: {
    const int k = 7;
    const int a[2] = {1, 2};
    r = get(&k) + first(a, 2);
    break;
  }
  default:
    break;
  }
  return r;
}

int break_before(int n)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  int r = 0;
  switch (n) {
  case 1: {
    if (n > 0 && r != 0) {
      break;
    }
    const int a[2] = {3, 4};
    r = first(a, 2);
    break;
  }
  }
  return r;
}

int two_sections(int n)
    CERASTES_ENSURES(r, r == 0 || r == 1 || r == 2)
{
  int r = 0;
  switch (n) {
  case 1: {
    const int k = 1;
    r = get(&k);
    break;
  }
  case 2: {
    const int k = 2;
    r = get(&k);
    break;
  }
  }
  return r;
}

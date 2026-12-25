// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a frozen scalar and array declared directly in a `switch` body inside a loop, left by `continue`, by `return`, by `break` and by `goto` out, each before and after the declaration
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

int leave_continue(int m)
    CERASTES_ENSURES(r, 0 <= r && r <= 30)
{
  int r = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= r && r <= 10 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    switch (i) {
    case 0:
      break;
    default:;
      if (m == 1) {
        i++;
        continue;
      }
      const int k = 4;
      const int a[2] = {1, 2};
      if (m == 2) {
        i++;
        continue;
      }
      r = r + get(&k) + first(a, 2);
      break;
    }
    i++;
  }
  return r;
}

int leave_return(int n)
{
  switch (n) {
  case 2:;
    const int k = 4;
    const int a[2] = {1, 2};
    return get(&k) + first(a, 2);
  }
  return 0;
}

int leave_goto(int n, int m)
{
  int r = 0;
  switch (n) {
  case 1:;
    if (m == 1) {
      goto out;
    }
    const int k = 4;
    if (m == 2) {
      goto out;
    }
    r = get(&k);
    break;
  }
out:
  return r;
}

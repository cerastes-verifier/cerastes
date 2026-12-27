// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2, "Which exits": a `return` and a `goto` out of an inner loop and of an inner `switch` past two frozen locals of two blocks, and a frozen scalar and array in a `do ... while (0)` left by `break`, `continue` and its end
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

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

int out_of_loop(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  int r = 0;
  {
    const int k = 1;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && r == 0)
    CERASTES_DECREASES(n - i)
    while (i < n) {
      const int a[2] = {1, 2};
      if (get(&k) == n) {
        r = first(a, 2);
        goto out;
      }
      i++;
    }
  }
out:
  return r;
}

int out_of_switch(int n)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  int r = 0;
  {
    const int k = 1;
    switch (n) {
    case 1: {
      const int a[2] = {2, 3};
      r = get(&k) + first(a, 2);
      goto out;
    }
    default:
      break;
    }
  }
out:
  return r;
}

int by_return(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 0 || r == 3)
{
  const int k = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    const int a[2] = {2, 3};
    if (i == 2) {
      return get(&k) + first(a, 2);
    }
    i++;
  }
  return 0;
}

void once(int n)
{
  do {
    const int k = n;
    const int a[2] = {n, 1};
    if (get(&k) == 1) {
      break;
    }
    if (first(a, 2) == 2) {
      continue;
    }
    int u = get(&k);
    CERASTES_CHECK(u == n);
    (void)u;
  } while (0);
}

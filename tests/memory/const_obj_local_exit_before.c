// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2, "Which exits": a `return`, a `break` and a `goto` out that stand BEFORE the declaration state `write` for a cell that is not yet frozen, and a loop before the declaration holds it at `write` (the cell is allocated where its block is entered)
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

int by_return(int n)
{
  if (n < 0) {
    return -1;
  }
  const int c = 5;
  const int a[2] = {1, 2};
  return get(&c) + first(a, 2);
}

int by_break(int n)
{
  int i = 0;
  int r = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= r && r <= 5)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == n) {
      break;
    }
    const int c = 5;
    const int a[2] = {1, 2};
    r = get(&c) + first(a, 2) - 1;
    i++;
  }
  return r;
}

int by_goto(int n)
{
  int r = 0;
  {
    if (n < 0) {
      goto out;
    }
    const int c = 5;
    const int a[2] = {1, 2};
    r = get(&c) + first(a, 2);
  }
out:
  return r;
}

int loop_first(void)
    CERASTES_ENSURES(r, r == 8)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s++;
    i++;
  }
  const int c = 5;
  const int a[2] = {1, 2};
  return get(&c) + first(a, 2) + s;
}

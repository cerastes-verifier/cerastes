// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2 and Audit L B1: a loop with `cerastes_reads(*c)` in its invariant whose pointer moves onto a `const` local, from a plain local, from a `reads` parameter and, for a pointer to a pointer, onto an `int *const` local
// Pre-registered from record 0078 item 2 and Audit L B1, before any run with its repair
#include <cerastes.h>
#include <stddef.h>

int from_local(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
    CERASTES_ENSURES(r, r == (n > 0 ? 2 : 1))
{
  int x = 1;
  const int k = 2;
  const int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c) && *c == (i > 0 ? 2 : 1))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    c = &k;
  }
  return *c;
}

int from_param(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  const int k = 3;
  const int *c = p;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_reads(*c))
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i++) {
    c = &k;
  }
  return *c;
}

int pointer_cell(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  int x = 1;
  int y = 2;
  int *p = &x;
  int *const q = &y;
  int *const *c = &p;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    c = &q;
  }
  // only `c` is compared: the loop keeps no liveness of `**c`, at the base too, so `*c` cannot be read here
  return c == NULL;
}

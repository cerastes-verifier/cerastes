// expect: error lifetime @ L25
// mode: c23, c++20
// twin: tests/memory/const_obj_local_loop_body.c
// Pins: the same at a `continue`, over a frozen array
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    const int a[2] = {i, 1};
    i++;
    if (i == 5) {
      keep(&a[1]);
      continue;  // <- here
    }
  }
  return i;
}

// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a loop clause `owns(*p)` holds where the function holds `owns_block(p)`
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in C
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
}

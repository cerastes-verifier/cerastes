// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_block.c
// Pins: the same over a parameter the function holds by `owns(*p)`, on a heap block too
// Pre-registered from record 0078 item 10 (Part M), before any run: a listed limit; the failing line (clause or `while`) is the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
}

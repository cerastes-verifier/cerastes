// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_two.c
// Pins: two atoms on one object: each takes what the function holds at the entry, so the second finds nothing (all members `const`, so no other member decides)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  const int tag;
};

int f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  struct item *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_owns(*c) && c == p && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return c->tag;
}

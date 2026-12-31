// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_lend_call.c
// Pins: the value read through the call is the member's
// Pre-registered (M4.8) for the joined tree, before its first run there; line corrected once after that run (it named the closing brace)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one {
  const int x;
};

int peek(const struct one *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x)
{
  return p->x;
}

static void of_member(struct one *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && q->x == 3)
    CERASTES_ENSURES(cerastes_owns(*q) && q->x == 3)
{
  struct one *c = q;
  int i = 0;
  [[maybe_unused]] int t = 3;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == q && t == 3)
  CERASTES_INVARIANT(i == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t = peek(c);
    if (c != NULL) {
      i++;
    }
  }
  CERASTES_CHECK(t == 4);  // <- here
}

int main(void)
{
  struct one a = {3};
  of_member(&a);
  return 0;
}

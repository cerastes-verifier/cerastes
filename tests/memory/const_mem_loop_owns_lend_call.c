// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop claims `cerastes_owns(*c)` of a structure with a `const` member (record 0078 item 10) and calls a function that reads it, the amount lent capped at the const share (record 0086 item 1)
// Pre-registered (M4.8) for the joined tree, before its first run there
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
  CERASTES_CHECK(t == 3);
}

int main(void)
{
  struct one a = {3};
  of_member(&a);
  return 0;
}

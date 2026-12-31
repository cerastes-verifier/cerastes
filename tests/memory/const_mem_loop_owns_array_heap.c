// expect: verified
// expect: native-ok
// c-only: C++ on the heap stays refused (record 0078 item 10)
// Pins: C: a `const` array member on a heap block under a loop clause `owns(*p)`: the owner writes it through a cast
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct rec {
  const int tag[2];
  long n;
};

static void f(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *(int *)&p->tag[i] = i;
    i++;
  }
}

int main(void)
{
  struct rec *p = (struct rec *)malloc(sizeof(struct rec));
  if (p == NULL) {
    return 0;
  }
  *(int *)&p->tag[0] = 9;
  *(int *)&p->tag[1] = 9;
  p->n = 0;
  f(p);
  free(p);
  return 0;
}

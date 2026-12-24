#include <cerastes.h>

struct pt {
  int count;
};

int probe(struct pt *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  (void)s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    if (i == 3) {
      return s->count;
    }
    i++;
  }
  return 0;
}

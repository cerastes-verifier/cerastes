#include <cerastes.h>

struct item {
  const int id;
  int count;
};

void clear(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == 0 && p->id == cerastes_old(p->id))
{
  p->count = 0;
}

int main(void)
{
  struct item s = {1, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    clear(&s);
    i++;
  }
  return s.count > 100;
}

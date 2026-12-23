#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
// question 726, second program as the draft writes it: this unit (the other unit calls poke(where()))
struct s { int k; };
struct s* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct s v;
  return &v;
}
void poke(struct s* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  p->k = 1;
  where()->k = 2;
  CERASTES_CHECK(p->k == 1);
}

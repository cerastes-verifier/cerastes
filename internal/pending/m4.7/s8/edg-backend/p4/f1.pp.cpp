#include "headpp.h"
/* the cell holds one, the clause says zero: postcondition must fail */
static struct holder *create(void)
    CERASTES_ENSURES(r, armed(r) && get(r) == zero)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == nullptr) { abort(); }
  h->cb = one;
  CERASTES_FOLD(armed(h));
  return h;
}

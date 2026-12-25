#include <cerastes.h>
#include <stddef.h>

using S = struct { int x; };

struct holder {
  int (*cb)(S *);
};

inline int tag(S *)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

void arm(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && h->cb == tag);  // <- here

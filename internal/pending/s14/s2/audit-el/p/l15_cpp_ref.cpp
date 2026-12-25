#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
namespace a { int m(node *h, int *k)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_REQUIRES(cerastes_owns_block(k))
    CERASTES_ENSURES(cerastes_owns_block(k))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
  { touch(h); if (*k > 2) { return *k; } *k = 1; return 0; }
}
node *id(node *h)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns_block(r))
{ touch(h); node *k = h; return k; }

#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
extern "C" unsigned long g(node *h, unsigned long k)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
{ touch(h); return k << 3u; }
template <class T> T tw(node *h, T k)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
{ touch(h); return k; }
int u(node *h)
    CERASTES_REQUIRES(h != nullptr && cerastes_owns_block(h))
    CERASTES_ENSURES(h != nullptr && cerastes_owns_block(h))
{ return tw<int>(h, 4) + (tw<bool>(h, true) ? 1 : 2); }

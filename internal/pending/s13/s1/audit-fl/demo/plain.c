#include <cerastes.h>
#include <stdlib.h>
struct record { int id; int other; };
void both(struct record *a, struct record *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  a->id = b->id;
}

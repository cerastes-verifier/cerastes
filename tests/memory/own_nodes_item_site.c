// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4 and 6 (a block site over a node with TWO link leaves to two predicates): `cerastes_owns_block(i)` over an `item` covers `i->next` with the ITEM instance and `i->sub` with the FOLDER instance (two units, in member order); `item_reset` writes `size` and gives the site back; `item_twice` calls it twice (each call hands the site over and gets it back)
// Pre-registered from record 0073 items 4 and 6 and the closure rule (a site covers each link leaf with its pointee's instance), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

void item_reset(struct item *i)
    CERASTES_REQUIRES(cerastes_owns_block(i))
    CERASTES_ENSURES(cerastes_owns_block(i))
{
  i->size = 0;
}

void item_twice(struct item *i)
    CERASTES_REQUIRES(cerastes_owns_block(i))
    CERASTES_ENSURES(cerastes_owns_block(i))
{
  item_reset(i);
  item_reset(i);
}

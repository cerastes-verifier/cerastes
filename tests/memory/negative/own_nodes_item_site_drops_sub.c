// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/own_nodes_item_site.c
// Pins: 0073 items 4, 7 and 12 (a store into the link `sub` that drops its folder): `i->sub = NULL` overwrites the leaf the site's closure gave a FOLDER instance for: the instance is held and no longer the leaf's value: one `leak` at the closing brace
// Pre-registered from record 0073 items 4, 7 and 12, before any run; one error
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
  i->sub = NULL;
}  // <- here

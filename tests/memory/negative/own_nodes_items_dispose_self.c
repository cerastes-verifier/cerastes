// expect: error termination @ L30
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 item 10 (S59 (m) `s59_m_self_items_fail`): `items_dispose` writes the node and calls itself on the same item: one `termination` at the call (the nodes `i` owns may not get fewer)
// Pre-registered from record 0073 items 10 and S59 (m)'s twin, before any run; one error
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

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f));

void items_dispose(struct item *i)
    CERASTES_REQUIRES(i == NULL || cerastes_owns_block(i))
{
  if (i != NULL) {
    i->size = 0;
    items_dispose(i);  // <- here
  }
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_dispose(f->items);
    free(f);
  }
}

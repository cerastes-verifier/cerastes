// expect: error leak @ L32
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 items 11 and 12 (S59 (m) `s59_m_leak_fail`): `items_dispose` without `items_dispose(i->next)`: the rest of the list is held at the end of the function and nothing hands it back: one `leak` at the closing brace (the nodes `i` owns)
// Pre-registered from record 0073 items 11 and 12 and S59 (m)'s twin, before any run; one error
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
    folder_dispose(i->sub);
    free(i);
  }
}  // <- here

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_dispose(f->items);
    free(f);
  }
}

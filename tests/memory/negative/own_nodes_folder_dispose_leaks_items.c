// expect: error leak @ L41
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 item 12 (leaks, per node predicate): `folder_dispose` frees the folder without handing `f->items` to `items_dispose`: the item list's instance is held at the end: one `leak` at the closing brace
// Pre-registered from record 0073 items 12, before any run; one error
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
    items_dispose(i->next);
    free(i);
  }
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    free(f);
  }
}  // <- here

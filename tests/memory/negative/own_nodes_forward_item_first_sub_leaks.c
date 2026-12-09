// expect: error leak @ L44
// mode: c23, c++20
// twin: tests/memory/own_nodes_forward_item_first.c
// Pins: 0073 items 1 and 12 (the order mirror, a link into another predicate): `items_dispose` frees each item without disposing `i->sub`: the folder's instance is held at the end: one `leak` at the closing brace
// Pre-registered from record 0073 items 1 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct folder;

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct folder *folder_new(int id)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  f->items = NULL;
  f->id = id;
  return f;
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f));

void items_dispose(struct item *i)
    CERASTES_REQUIRES(i == NULL || cerastes_owns_block(i))
{
  if (i != NULL) {
    items_dispose(i->next);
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

int main(void)
{
  struct folder *f = folder_new(1);
  folder_dispose(f);
  return 0;
}

// expect: error permission @ L97
// mode: c23, c++20
// twin: tests/memory/own_nodes_folders.c
// Pins: 0073 items 4 and 8 (a use after dispose, the consumer (F)): `main` disposes `b` and then adds an item to it: `folder_add`'s block site finds no token for the freed folder: one `permission` at the call (as own_tree_use_after_release.c)
// Pre-registered from record 0073 items 4 and 8 and port.md (F), before any run; one error (UNSURE: that the call reports only `permission`)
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

void folder_add(struct folder *f, int size)
    CERASTES_REQUIRES(cerastes_owns_block(f))
    CERASTES_ENSURES(cerastes_owns_block(f))
{
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = f->items;
  i->sub = NULL;
  i->size = size;
  f->items = i;
}

struct folder *folder_wrap(struct folder *inner, int id)
    CERASTES_REQUIRES(inner == NULL || cerastes_owns_block(inner))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = NULL;
  i->sub = inner;
  i->size = 0;
  f->items = i;
  f->id = id;
  CERASTES_FOLD(cerastes_owns_block(i));
  return f;
}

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
    items_dispose(f->items);
    free(f);
  }
}

int main(void)
{
  struct folder *a = folder_new(1);
  struct folder *b = folder_wrap(a, 2);
  folder_add(b, 10);
  folder_dispose(b);
  folder_add(b, 20);  // <- here
  return 0;
}

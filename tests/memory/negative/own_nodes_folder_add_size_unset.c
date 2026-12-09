// expect: error uninitialized @ L34
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_add.c
// Pins: 0073 item 8 (the fold on demand over a node of a mutual cycle reads the flag of every cell): the new item's `size` is never written: the fold on demand at the end reports `uninitialized` (the pattern of own_list_push_value_unset.c)
// Pre-registered from record 0073 items 8, before any run; one error at the closing brace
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
  (void)size;
  f->items = i;
}  // <- here

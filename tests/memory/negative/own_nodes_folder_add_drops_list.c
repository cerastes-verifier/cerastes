// expect: error leak @ L34
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_add.c
// Pins: 0073 items 7 and 12 (a store into a link of a mutual cycle that drops a list): `i->next = NULL` instead of `f->items`: the old item list's instance, held for the leaf `f->items`, is overwritten by `f->items = i` and no longer the leaf's value: one `leak` at the closing brace (text: the nodes `f` owns)
// Pre-registered from record 0073 items 7 and 12 and S59 (m), before any run; one error (UNSURE: the line is the closing brace)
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
  i->next = NULL;
  i->sub = NULL;
  i->size = size;
  f->items = i;
}  // <- here

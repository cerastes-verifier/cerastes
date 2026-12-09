// expect: error uninitialized @ L31
// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_new.c
// Pins: 0073 items 8 and 5 (the fold on demand over the link of a mutual cycle, the flag row and the held row): `folder_new` without `f->items = NULL`: the link has no value, so the fold on demand at the `return` reports the link's flag row (`uninitialized`) and the nested held row (`permission`): one cause, two errors at the `return` (the pattern of own_list_create_next_unset.c)
// Pre-registered from record 0073 items 5 and 8 and own_list_create_next_unset.c's pattern (two errors at the return, one cause), before any run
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
  f->id = id;
  return f;  // <- here
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 8 and 9 (a block site over a node of a mutual cycle, port.md (F) `folder_add`): the site over `f` covers its one link leaf `items` with the instance of the ITEM predicate over `f->items` (item 4: the link's pointee predicate, not the folder's own); `i->next = f->items` hands the old list to the new item, `f->items = i` stores a block the function holds (item 7), and the end folds the new item on demand: its `next` holds the old list, its `sub` is NULL (the empty instance of the FOLDER predicate)
// Pre-registered from record 0073 items 4, 7, 8 and 9 and port.md (F), before any run; verifies in both modes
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
  i->size = size;
  f->items = i;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2 and 10 (port.md (F)'s disposers, S59 (m)): `folder_dispose` and `items_dispose` call each other: a recursion cycle through TWO node predicates, each function with the implied instance measure over its own parameter (`PL(folder)` and `PL(item)`); each call is on a link of the open node (item 11's argument form, the nested fact from the inserted `unfold`), so Silicon's check on the nesting relation holds across the two predicates; `free` finds the block whole; `items_dispose` calls `folder_dispose(i->sub)` (the link's pointee predicate) and `items_dispose(i->next)` (its own); the forward declaration of `folder_dispose` carries the contract
// Pre-registered from record 0073 items 2, 10 and 11 and S59 (m) (the disposers verify with the implied measures), before any run; verifies in both modes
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
    items_dispose(f->items);
    free(f);
  }
}

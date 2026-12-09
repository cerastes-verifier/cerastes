// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 5 (the structures of port.md (F)): `folder` and `item` own each other (`folder.items` points to `item`, `item.sub` points back), so each is a node on one cycle of the owning graph though no link points to its own structure's type from `folder`; `struct item;` is declared first (the node test reads the front end's field lists); `folder_new` returns a fresh folder with `items == NULL` (the empty instance of the item predicate), the result instance `r == NULL || cerastes_owns_block(r)` with `r != NULL` beside it, the fold on demand at the return runs over the link `items` with the item predicate's empty instance
// Pre-registered from record 0073 items 1, 2 and 5 and port.md (F), before any run; verifies in both modes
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

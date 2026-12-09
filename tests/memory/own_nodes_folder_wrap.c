// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 4, 5, 6 and 8 (port.md (F) `folder_wrap`): two nodes are open at the `return` (`f` and `i`), the fold on demand is one node deep, so the inner item is folded by hand with the written `CERASTES_FOLD(cerastes_owns_block(i))`; `i->sub = inner` hands the argument's folder instance (or the empty one) to the item, the item's fold takes the FOLDER instance as its held row, and the result is `r == NULL || cerastes_owns_block(r)` with `r != NULL`
// Pre-registered from record 0073 items 4, 5, 6 and 8 and port.md (F) (S59 (m): `folder_wrap` with its written fold verifies), before any run; verifies in both modes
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

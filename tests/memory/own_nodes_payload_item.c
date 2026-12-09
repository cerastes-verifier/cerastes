// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (the folder/item consumer (F) with a payload on `item`): `item` has TWO links (`next`, `sub`: a node of the cycle with `folder`) and a payload `rec`; `item_push` folds the new item on demand at the `return`: the empty instance of `item` for `next`'s old list and of `folder` for `sub`, then the payload's rows, in member order
// Pre-registered from record 0073 items 1, 2, 8 (links first, payloads after, in member order), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct record {
  int id;
  int score;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  CERASTES_OWNING struct record *rec;
  int size;
};

struct item *item_push(struct item *rest, int size, int id)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  rec->score = 0;
  i->next = rest;
  i->sub = NULL;
  i->rec = rec;
  i->size = size;
  return i;
}

// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 between structures that own each other: `folder_wrap` returns with the folder and the item open and the fold on demand closes the item below the folder
// Verifies since 0073 item 17 (S13); it pinned the one-node limit before (answer 1203)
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
  return f;
}

// expect: error uninitialized @ L38
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_wrap_no_fold.c
// Pins: 0073 item 17 between structures that own each other: `folder_wrap` leaves `i->size` unset: the nested fold of the item below the folder reports the value row of the other predicate
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `uninitialized` at the marked line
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
  f->items = i;
  f->id = id;
  return f;  // <- here
}

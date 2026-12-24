// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/own_deep_folder_two_items.c
// Pins: the second item (two nodes below the folder) owns the same folder as the first: the first owner consumed it, so the second owner's nested fold cannot take it
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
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

struct folder *folder_wrap_two(struct folder *inner, int id)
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
  struct item *j = (struct item *)malloc(sizeof(struct item));
  if (j == NULL) {
    abort();
  }
  j->next = NULL;
  j->sub = inner;
  j->size = 0;
  i->next = j;
  i->sub = inner;
  i->size = 1;
  f->items = i;
  f->id = id;
  return f;  // <- here
}

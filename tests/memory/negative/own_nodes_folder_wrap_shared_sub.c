// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_wrap.c
// Pins: 0073 item 8 (the held row for a link whose instance a first fold consumed): two items `i1` and `i2` get the SAME `inner` folder as their `sub`; `i1`'s written fold consumes the folder's instance, so `i2`'s written fold cannot take it for its held row (a second owner of one folder): one `permission` at the second `CERASTES_FOLD`
// Pre-registered from record 0073 items 8 and 6 (two items sharing a sub-folder: the held row as it applies, the pair and sibling rows being between instances of one predicate in one node or one clause list), before any run; one error (UNSURE: the line is the second written fold's)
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

struct folder *folder_twins(struct folder *inner, int id)
    CERASTES_REQUIRES(inner == NULL || cerastes_owns_block(inner))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  struct item *i1 = (struct item *)malloc(sizeof(struct item));
  if (i1 == NULL) {
    abort();
  }
  struct item *i2 = (struct item *)malloc(sizeof(struct item));
  if (i2 == NULL) {
    abort();
  }
  i1->next = NULL;
  i1->sub = inner;
  i1->size = 0;
  i2->next = i1;
  i2->sub = inner;
  i2->size = 0;
  f->items = i2;
  f->id = id;
  CERASTES_FOLD(cerastes_owns_block(i1));
  CERASTES_FOLD(cerastes_owns_block(i2));  // <- here
  return f;
}

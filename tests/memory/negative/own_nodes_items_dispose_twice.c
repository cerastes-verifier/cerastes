// expect: error permission @ L33
// expect: error termination @ L33
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 item 10 (a second call on a subtree a first call consumed, as own_tree_rec_dispose_twice.c, across two predicates): `n = i->next; items_dispose(n); items_dispose(n);` the second call is on a list the first consumed: the fold on demand's token row (`permission`) and `termination` at the one call: one cause, two errors at one line
// Pre-registered from record 0073 items 10, before any run; two errors at one line (UNSURE: the order and the text do not matter, the harness compares the multiset)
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
    struct item *n = i->next;
    items_dispose(n);
    items_dispose(n);  // <- here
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
